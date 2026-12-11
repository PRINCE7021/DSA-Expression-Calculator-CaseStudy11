#include "evaluator.hpp"                                // Core evaluator declarations aur metrics struct include kar rahe hain
#include <cmath>                                        // std::fabs() aur std::sqrt() float comparison aur stddev ke liye
#include <fstream>                                      // std::ofstream CSV output files write karne ke liye
#include <iomanip>                                      // std::setw aur std::setprecision table formatting ke liye
#include <iostream>                                     // std::cout aur std::cerr console output ke liye
#include <random>                                       // std::mt19937 deterministic random benchmark generator ke liye
#include <sstream>                                      // std::ostringstream string building aur number formatting ke liye

namespace {                                             // Anonymous namespace: helper functions sirf isi file tak limited hain

struct TestCase {                                       // Ek validation test case ki saari details rakhne ka struct
    int id;                                             // Serial test number (1..25)
    const char* cat;                                    // Test category (e.g., Operator Precedence, Division by Zero)
    const char* expr;                                   // Input arithmetic expression string
    bool isErr;                                         // True agar error expect ho, false agar numeric output expect ho
    double val;                                         // Expected numeric answer (jab isErr == false)
    const char* key;                                    // Expected error keyword (jab isErr == true)
};

// CSV-safe helper: commas, quotes, tabs aur newlines ko properly escape karta hai
std::string csvEscape(const std::string& s) {
    std::string out = "\"";                             // CSV cell ko opening double-quote se start kiya
    for (char c : s) {                                  // Input string ke har character par iterate kar rahe hain
        if (c == '"') out += "\"\"";                    // Double-quote ko CSV standard ke hisaab se "" mein badla
        else if (c == '\n') out += "\\n";               // Newline ko readable \n text mein badla
        else if (c == '\t') out += "\\t";               // Tab ko readable \t text mein badla
        else out += c;                                  // Baaki normal characters as-is append kiye
    }
    return out + "\"";                                  // Closing double-quote laga kar string return ki
}

// Random valid expression generator (~target tokens, + - * /, decimals aur depth<=6 brackets)
std::string buildRandomExpr(std::size_t target, std::mt19937& rng, std::size_t& actual) {
    const char ops[] = {'+', '-', '*', '/'};            // 4 supported binary operators array
    std::uniform_int_distribution<int> opD(0, 3);       // Random operator index [0..3] pick karne ke liye
    std::uniform_int_distribution<int> numD(1, 99);     // Random operand value [1..99] pick karne ke liye
    std::uniform_int_distribution<int> pct(0, 99);      // Percentage probability roll [0..99] ke liye
    std::size_t goal = target | 1;                      // Valid binary infix expr mein hamesha odd tokens hote hain
    std::ostringstream os;                              // Generated expression build karne ka stream
    actual = 0;                                         // Actual generated tokens counter reset kiya
    int open = 0;                                       // Abhi kitne '(' brackets open hain uska counter
    bool afterDiv = false;                              // Flag: kya abhi-abhi '/' aaya hai (small zero-cancel avoid karne ke liye)

    while (true) {                                      // Token budget poora hone tak expression build loop
        while (open < 6 && actual + open + 5 <= goal && pct(rng) < 22) { // 22% chance: depth<=6 par '(' open karo
            os << "( ";                                 // Opening bracket stream mein likha
            ++actual;                                   // Token counter +1
            ++open;                                     // Open bracket count +1
        }
        os << (afterDiv ? numD(rng) + 5 : numD(rng));   // Number emit kiya ('/' ke baad thoda bada non-zero number)
        if (pct(rng) < 25) os << ".5";                  // 25% chance: decimal '.5' add karke float test cover kiya
        ++actual;                                       // Number token count +1
        afterDiv = false;                               // Division flag reset kiya
        while (open > 0 && (actual + open >= goal || pct(rng) < 30)) { // Budget khatam hone par ya 30% chance se ')' close karo
            os << " )";                                 // Closing bracket likha
            ++actual;                                   // Token counter +1
            --open;                                     // Open bracket count -1
        }
        if (actual + open + 2 > goal) {                 // Agar aur operator+number ki jagah nahi bachi
            while (open-- > 0) { os << " )"; ++actual; } // Bache hue saare '(' close karke expression balance karo
            break;                                      // Generator loop finish karo
        }
        char op = ops[opD(rng)];                        // Random operator pick kiya
        os << ' ' << op << ' ';                         // Operator stream mein spaces ke saath likha
        ++actual;                                       // Operator token count +1
        afterDiv = (op == '/');                         // Note kiya ki agla number '/' ke baad aa raha hai
    }
    return os.str();                                    // Complete valid random expression return karo
}

// Average (mean) compute karne ka helper
double mean(const std::vector<double>& v) {
    double s = 0;                                       // Sum accumulator initialize kiya
    for (double x : v) s += x;                          // Saare elements ka sum nikala
    return s / v.size();                                // Total elements se divide karke mean return kiya
}

// Standard deviation compute karne ka helper
double stddev(const std::vector<double>& v, double m) {
    double s = 0;                                       // Squared deviation sum initialize kiya
    for (double x : v) s += (x - m) * (x - m);          // Har value ka (x - mean)^2 add kiya
    return std::sqrt(s / v.size());                     // Variance ka square root return kiya
}

}  // namespace                                         // Anonymous namespace end

int main(int argc, char* argv[]) {
    if (argc == 3 && std::string(argv[1]) == "--eval") { // Agar CLI se '--eval "<expr>"' pass kiya gaya ho
        try {                                           // Safe execution taaki error aane par program crash na ho
            calc::EvalMetrics m1, m2;                   // Dono approaches ke metrics structs banaye
            double r1 = calc::evaluateInfixPostfix(argv[2], m1); // Approach 1 se evaluate kiya
            double r2 = calc::evaluateTwoStack(argv[2], m2);     // Approach 2 se evaluate kiya
            std::cout << "Postfix: " << r1 << " (" << m1.total_time_us << " us)\n"; // Approach 1 result + time print kiya
            std::cout << "TwoStk : " << r2 << " (" << m2.total_time_us << " us)\n"; // Approach 2 result + time print kiya
            return 0;                                   // Clean exit status 0
        } catch (const std::exception& e) {             // Agar invalid syntax ya div-by-zero exception aaye
            std::cerr << e.what() << "\n";              // Descriptive error message print karo
            return 1;                                   // Non-zero exit code 1 return karo
        }
    }

    // ==================== 1. VALIDATION SUITE (25 TEST CASES) ====================
    const TestCase tests[] = {
        {1,  "Basic Operations",      "12 + 8 - 4",                      false, 16,    ""},
        {2,  "Operator Precedence",   "2 + 3 * 4 - 6 / 2",               false, 11,    ""},
        {3,  "Left Associativity",    "20 - 5 - 3",                      false, 12,    ""},
        {4,  "Division Associativity","48 / 6 / 2",                      false, 4,     ""},
        {5,  "Parentheses Override",  "(2 + 3) * (4 - 1)",               false, 15,    ""},
        {6,  "Nested Parentheses",    "((((10 + 2) * 3) - 6) / (2 + 3))",false, 6,     ""},
        {7,  "Floating-Point & Multi","125.5 + 24.5 * 2.0 - 10.25 / 0.5",false, 154,   ""},
        {8,  "Floating Division",     "7 / 2 + 1 / 4",                   false, 3.75,  ""},
        {9,  "Arbitrary Whitespace",  "  \t 12  +  \n ( 8 * 3 ) - 4  ",  false, 32,    ""},
        {10, "Boundary Single Num",   "42",                              false, 42,    ""},
        {11, "Boundary Wrapped Num",  "((( 7.5 )))",                     false, 7.5,   ""},
        {12, "Long Chained Expr",     "1 + 2 * 3 - 4 / 2 + 5 * 6 - 7 + 8 / 4 + 9 * 2 - 10 + 11 * 3 - 12 / 3 + 14 - 15 / 5 + 16 * 2 - 18", false, 92, ""},
        {13, "Deep Precedence Mix",   "100 - (20 + 30 * (2 + 1)) / 5",   false, 78,    ""},
        {14, "Direct Div By Zero",    "10 / 0",                          true,  0,     "Division by zero"},
        {15, "Computed Div By Zero",  "10 / (5 - 2 - 3)",                true,  0,     "Division by zero"},
        {16, "Float Cancel Div Zero", "25 / (0.1 + 0.2 - 0.3)",          true,  0,     "Division by zero"},
        {17, "Unbalanced Missing )",  "((2 + 3) * 4",                    true,  0,     "Unbalanced parentheses"},
        {18, "Unbalanced Extra )",    "2 + 3) * 4",                      true,  0,     "Unbalanced parentheses"},
        {19, "Empty Parentheses",     "5 + () * 2",                      true,  0,     "Empty parentheses"},
        {20, "Empty Input String",    "   \t  ",                         true,  0,     "Empty input"},
        {21, "Consecutive Operators", "5 + * 3",                         true,  0,     "Consecutive operators"},
        {22, "Missing Leading Opnd",  "* 5 + 2",                         true,  0,     "Missing operand"},
        {23, "Missing Trailing Opnd", "5 + 3 *",                         true,  0,     "Missing operand"},
        {24, "Invalid Character",     "5 + a * 2",                       true,  0,     "Invalid character"},
        {25, "Missing Operator",      "5 (2 + 3)",                       true,  0,     "Missing operator"}
    };

    std::ofstream tcsv("data/test_results.csv");        // Validation results export karne ke liye CSV file open ki
    tcsv << "test_id,category,expression,expected_status,expected_output,postfix_status,postfix_output,"
         << "twostack_status,twostack_output,match_status,postfix_time_us,twostack_time_us,"
         << "postfix_aux_elems,twostack_aux_elems\n";   // CSV header row write ki
    int pass = 0;                                       // Kitne test cases pass hue count karne ke liye

    for (const auto& t : tests) {                       // Har ek of 25 validation test cases par loop chalaya
        calc::EvalMetrics m1, m2;                       // Dono approaches ke liye fresh metrics structs banaye
        std::string s1 = "OK", s2 = "OK", o1, o2;       // Status aur output strings initialize kiye
        double v1 = 0, v2 = 0;                          // Numeric results store karne ke variables
        try {                                           // Approach 1 run karke output/error capture kiya
            v1 = calc::evaluateInfixPostfix(t.expr, m1);
            std::ostringstream ss; ss << v1; o1 = ss.str();
        } catch (const std::exception& e) { s1 = "ERROR"; o1 = e.what(); }
        try {                                           // Approach 2 run karke output/error capture kiya
            v2 = calc::evaluateTwoStack(t.expr, m2);
            std::ostringstream ss; ss << v2; o2 = ss.str();
        } catch (const std::exception& e) { s2 = "ERROR"; o2 = e.what(); }

        // Check: dono approaches expected result ya expected error keyword se 100% match karte hain ya nahi
        bool ok = t.isErr
            ? (s1 == "ERROR" && s2 == "ERROR" && o1.find(t.key) != std::string::npos && o2.find(t.key) != std::string::npos)
            : (s1 == "OK" && s2 == "OK" && std::fabs(v1 - t.val) < 1e-6 && std::fabs(v2 - t.val) < 1e-6);
        pass += ok;                                     // Pass count increment kiya agar test match hua
        std::ostringstream ex; if (t.isErr) ex << t.key; else ex << t.val; // Expected column string format kiya
        tcsv << t.id << "," << csvEscape(t.cat) << "," << csvEscape(t.expr) << ","
             << (t.isErr ? "ERROR" : "OK") << "," << csvEscape(ex.str()) << ","
             << s1 << "," << csvEscape(o1) << "," << s2 << "," << csvEscape(o2) << ","
             << (ok ? "PASS" : "FAIL") << "," << m1.total_time_us << "," << m2.total_time_us << ","
             << m1.peak_aux_elements << "," << m2.peak_aux_elements << "\n"; // Row CSV mein write ki
    }
    std::cout << "Validation Passed: " << pass << "/25\n"; // Total validation score console par print kiya

    // ==================== 2. SCALABILITY BENCHMARK (N = 100..50,000) ====================
    std::ofstream bcsv("data/benchmark_metrics.csv");   // Benchmark averages export karne ke liye CSV file open ki
    bcsv << "target_tokens,avg_actual_tokens,iterations,postfix_avg_total_us,postfix_std_total_us,"
         << "twostack_avg_total_us,twostack_std_total_us,postfix_avg_algo_us,postfix_std_algo_us,"
         << "twostack_avg_algo_us,twostack_std_algo_us,postfix_avg_aux_elems,twostack_avg_aux_elems,"
         << "postfix_avg_aux_bytes,twostack_avg_aux_bytes\n"; // Benchmark CSV header write kiya
    std::mt19937 rng(42);                               // Fixed seed 42 taaki results reproducible rahein
    volatile double sink = 0;                           // Volatile sink taaki compiler -O2 calculation optimize out na kare

    for (std::size_t n : {100, 500, 1000, 5000, 10000, 50000}) { // 6 input sizes par benchmark loop
        std::vector<double> pt, tt, pa, ta, pe, te, pb, tb, ak;  // 50 runs ke stats store karne ke vectors
        for (int it = 0; it < 50;) {                    // Har input size par 50 valid iterations chalani hain
            std::size_t tok = 0;                        // Actual token count holder
            std::string e = buildRandomExpr(n, rng, tok); // Random valid expression generate kiya
            calc::EvalMetrics m1, m2;                   // Metrics structs reset kiye
            try {
                if (it % 2) {                           // Odd iteration: pehle TwoStack phir Postfix (cache bias rokne ke liye)
                    sink += calc::evaluateTwoStack(e, m2);
                    sink += calc::evaluateInfixPostfix(e, m1);
                } else {                                // Even iteration: pehle Postfix phir TwoStack
                    sink += calc::evaluateInfixPostfix(e, m1);
                    sink += calc::evaluateTwoStack(e, m2);
                }
            } catch (...) { continue; }                 // Agar random subtraction se div-by-zero hua toh skip karke naya expr lo
            pt.push_back(m1.total_time_us); tt.push_back(m2.total_time_us); // Total runtimes record kiye
            pa.push_back(m1.algo_time_us);  ta.push_back(m2.algo_time_us);  // Core algo runtimes record kiye
            pe.push_back(m1.peak_aux_elements); te.push_back(m2.peak_aux_elements); // Aux element peaks save kiye
            pb.push_back(m1.peak_aux_bytes);    tb.push_back(m2.peak_aux_bytes);    // Aux byte peaks save kiye
            ak.push_back(tok);                          // Actual token count save kiya
            ++it;                                       // Successful iteration count +1 kiya
        }
        double mp = mean(pt), mt = mean(tt), map = mean(pa), mat = mean(ta); // 50 runs ke means calculate kiye
        bcsv << std::fixed << std::setprecision(2) << n << "," << std::setprecision(1) << mean(ak) << ",50,"
             << std::setprecision(2) << mp << "," << stddev(pt, mp) << "," << mt << "," << stddev(tt, mt) << ","
             << map << "," << stddev(pa, map) << "," << mat << "," << stddev(ta, mat) << ","
             << std::setprecision(1) << mean(pe) << "," << mean(te) << "," << mean(pb) << "," << mean(tb) << "\n"; // Row CSV mein save ki
        std::cout << std::fixed << std::setprecision(2) << "N=" << std::setw(5) << n
                  << " | PF: " << mp << " us (" << std::setprecision(1) << mean(pe) << " elems)"
                  << " | TS: " << std::setprecision(2) << mt << " us (" << std::setprecision(1) << mean(te) << " elems)\n"; // Summary print kiya
    }

    // ==================== 3. ADVERSARIAL DEEP-NESTING STRESS TEST ====================
    std::string deep = "1";                             // Base operand '1' se start kiya
    for (int i = 0; i < 2000; ++i) deep = "(" + deep + " + 1)"; // 2000-level deep nested expression '(((1+1)...)))' banaya
    calc::EvalMetrics dm1, dm2;                         // Stress test metrics structs banaye
    sink += calc::evaluateInfixPostfix(deep, dm1);      // Approach 1 par deep-nested expression run kiya
    sink += calc::evaluateTwoStack(deep, dm2);          // Approach 2 par deep-nested expression run kiya
    std::cout << "Worst-Case Deep Nesting (depth=2000, ~10k tokens) | PF Aux: "
              << dm1.peak_aux_elements << " elems | TS Aux: " << dm2.peak_aux_elements << " elems\n"; // Stress memory print ki
    return 0;                                           // Program cleanly exit kiya
}
