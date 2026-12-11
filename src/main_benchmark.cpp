#include "evaluator.hpp"                               // Dono evaluators aur Token utilities include karo
#include <cmath>                                         // fabs aur sqrt math calculations ke liye
#include <fstream>                                       // CSV result files likhne ke liye
#include <iomanip>                                       // Output formatting (setprecision/setw) ke liye
#include <iostream>                                      // Console status aur CLI print ke liye
#include <random>                                        // Random benchmark expressions banane (mt19937)
#include <sstream>                                       // String stream fast expression building ke liye

namespace {                                              // File-local helper utilities namespace
struct Test { int id; const char *cat, *expr; bool err; double val; const char* key; }; // Validation test case ka struct
std::string csv(const std::string& s) { std::string o = "\""; for (char c : s) o += (c == '"') ? "\"\"" : (c == '\n') ? "\\n" : (c == '\t') ? "\\t" : std::string(1, c); return o + "\""; } // String ko CSV-safe quotes mein wrap karo
std::string genExpr(std::size_t target, std::mt19937& rng, std::size_t& actual) { // Random balanced arithmetic expression generator
    const char ops[] = {'+', '-', '*', '/'};             // Allowed 4 arithmetic operators list
    std::uniform_int_distribution<int> opD(0, 3), numD(1, 99), pct(0, 99); // Random operator, operand aur chance distributions
    std::size_t goal = target | 1; std::ostringstream os; actual = 0; int open = 0; bool div = false; // Odd target size aur state trackers set karo
    while (true) {                                       // Target tokens poore hone tak expression banao
        while (open < 6 && actual + open + 5 <= goal && pct(rng) < 22) { os << "( "; ++actual; ++open; } // Depth<=6 '(' kholo
        os << (div ? numD(rng) + 5 : numD(rng)) << (pct(rng) < 25 ? ".5" : ""); ++actual; div = false; // Operand likho (/ ke baad >=6 se zero roko)
        while (open > 0 && (actual + open >= goal || pct(rng) < 30)) { os << " )"; ++actual; --open; } // Matching ')' band karo
        if (actual + open + 2 > goal) { while (open-- > 0) { os << " )"; ++actual; } break; } // End par sab open '(' close karke break karo
        char op = ops[opD(rng)]; os << ' ' << op << ' '; ++actual; div = (op == '/'); // Agla random operator add karo aur '/' flag set karo
    }                                                    // Expression builder loop band
    return os.str();                                     // Generated expression string return karo
}                                                        // genExpr function band
double avg(const std::vector<double>& v) { double s = 0; for (double x : v) s += x; return s / v.size(); } // Vector values ka mean nikaalo
double sd(const std::vector<double>& v, double m) { double s = 0; for (double x : v) s += (x - m) * (x - m); return std::sqrt(s / v.size()); } // Population standard deviation calculate karo
bool evalOne(const std::string& e) {                     // Ek expression dono approaches se solve aur print karo
    try { calc::EvalMetrics m1, m2; m1.want_rpn = true; double v1 = calc::evaluateInfixPostfix(e, m1), v2 = calc::evaluateTwoStack(e, m2); std::cout << "Postfix RPN : " << m1.rpn << "\nPostfix Ans : " << v1 << " (" << m1.total_time_us << " us)\nTwoStk Ans  : " << v2 << " (" << m2.total_time_us << " us)\n"; return true; } // Postfix RPN aur dono calculated answers print karo
    catch (const std::exception& err) { std::cout << "Error: " << err.what() << "\n"; return false; } // Div-by-zero ya syntax error safely dikhao
}                                                        // evalOne helper yahan band
}                                                        // Anonymous namespace yahan band

int main(int argc, char* argv[]) {                       // Program entry point (CLI, -i ya benchmark)
    if (argc == 3 && std::string(argv[1]) == "--eval") return evalOne(argv[2]) ? 0 : 1; // Single CLI expression evaluate karo
    if (argc == 2 && std::string(argv[1]) == "-i") {     // Interactive terminal calculator mode (-i)
        for (std::string line; std::cout << "Enter expression (or 'exit'): " << std::flush && std::getline(std::cin, line);) { // User input line-by-line padho
            std::size_t a = line.find_first_not_of(" \t\r\n"), b = line.find_last_not_of(" \t\r\n"); // Leading aur trailing whitespace range dhoondo
            line = (a == std::string::npos) ? "" : line.substr(a, b - a + 1); // Whitespace trim karke clean string banao
            if (line == "exit" || line == "quit") break; // 'exit' ya 'quit' par loop turant band karo
            evalOne(line);                               // Expression solve karo; error par loop chalta rahega
        }                                                // Interactive loop band
        return 0;                                        // Interactive session cleanly exit karo
    }                                                    // Interactive mode block band
    const Test tests[] = {                               // 25 edge-case & validation tests
        {1,"Basic Operations","12 + 8 - 4",0,16,""}, {2,"Operator Precedence","2 + 3 * 4 - 6 / 2",0,11,""}, {3,"Left Associativity","20 - 5 - 3",0,12,""}, {4,"Division Associativity","48 / 6 / 2",0,4,""}, // Cases 1-4: basics aur precedence
        {5,"Parentheses Override","(2 + 3) * (4 - 1)",0,15,""}, {6,"Nested Parentheses","((((10 + 2) * 3) - 6) / (2 + 3))",0,6,""}, {7,"Floating-Point & Multi","125.5 + 24.5 * 2.0 - 10.25 / 0.5",0,154,""}, {8,"Floating Division","7 / 2 + 1 / 4",0,3.75,""}, // Cases 5-8: brackets aur floats
        {9,"Arbitrary Whitespace","  \t 12  +  \n ( 8 * 3 ) - 4  ",0,32,""}, {10,"Boundary Single Num","42",0,42,""}, {11,"Boundary Wrapped Num","((( 7.5 )))",0,7.5,""}, {12,"Long Chained Expr","1 + 2 * 3 - 4 / 2 + 5 * 6 - 7 + 8 / 4 + 9 * 2 - 10 + 11 * 3 - 12 / 3 + 14 - 15 / 5 + 16 * 2 - 18",0,92,""}, // Cases 9-12: spaces, boundary, long chain
        {13,"Deep Precedence Mix","100 - (20 + 30 * (2 + 1)) / 5",0,78,""}, {14,"Direct Div By Zero","10 / 0",1,0,"Division by zero"}, {15,"Computed Div By Zero","10 / (5 - 2 - 3)",1,0,"Division by zero"}, {16,"Float Cancel Div Zero","25 / (0.1 + 0.2 - 0.3)",1,0,"Division by zero"}, // Cases 13-16: mixed precedence & div-by-zero
        {17,"Unbalanced Missing )","((2 + 3) * 4",1,0,"Unbalanced parentheses"}, {18,"Unbalanced Extra )","2 + 3) * 4",1,0,"Unbalanced parentheses"}, {19,"Empty Parentheses","5 + () * 2",1,0,"Empty parentheses"}, {20,"Empty Input String","   \t  ",1,0,"Empty input"}, // Cases 17-20: brackets aur empty input errors
        {21,"Consecutive Operators","5 + * 3",1,0,"Consecutive operators"}, {22,"Missing Leading Opnd","* 5 + 2",1,0,"Missing operand"}, {23,"Missing Trailing Opnd","5 + 3 *",1,0,"Missing operand"}, {24,"Invalid Character","5 + a * 2",1,0,"Invalid character"}, {25,"Missing Operator","5 (2 + 3)",1,0,"Missing operator"} // Cases 21-25: malformed syntax errors
    };                                                   // Validation test table band
    std::ofstream tcsv("data/test_results.csv");         // Validation output CSV file kholo
    tcsv << "test_id,category,expression,expected_status,expected_output,postfix_status,postfix_output,twostack_status,twostack_output,match_status,postfix_time_us,twostack_time_us,postfix_aux_elems,twostack_aux_elems\n"; // CSV header row likho
    int pass = 0;                                        // Passed test cases counter
    for (const auto& t : tests) {                        // Har validation test run karo
        calc::EvalMetrics m1, m2; std::string s1 = "OK", s2 = "OK", o1, o2; double v1 = 0, v2 = 0; // Per-test variables initialize karo
        try { v1 = calc::evaluateInfixPostfix(t.expr, m1); std::ostringstream ss; ss << v1; o1 = ss.str(); } catch (const std::exception& e) { s1 = "ERROR"; o1 = e.what(); } // Approach 1 run karke output/error pakdo
        try { v2 = calc::evaluateTwoStack(t.expr, m2); std::ostringstream ss; ss << v2; o2 = ss.str(); } catch (const std::exception& e) { s2 = "ERROR"; o2 = e.what(); } // Approach 2 run karke output/error pakdo
        bool ok = t.err ? (s1 == "ERROR" && s2 == "ERROR" && o1.find(t.key) != std::string::npos && o2.find(t.key) != std::string::npos) : (s1 == "OK" && s2 == "OK" && std::fabs(v1 - t.val) < 1e-6 && std::fabs(v2 - t.val) < 1e-6); // 100% parity verify karo
        pass += ok; std::ostringstream ex; if (t.err) ex << t.key; else ex << t.val; // Pass count update aur expected string banao
        tcsv << t.id << "," << csv(t.cat) << "," << csv(t.expr) << "," << (t.err ? "ERROR" : "OK") << "," << csv(ex.str()) << "," << s1 << "," << csv(o1) << "," << s2 << "," << csv(o2) << "," << (ok ? "PASS" : "FAIL") << "," << m1.total_time_us << "," << m2.total_time_us << "," << m1.peak_aux_elements << "," << m2.peak_aux_elements << "\n"; // Test result row CSV mein likho
    }                                                    // Validation loop band
    std::cout << "Validation Passed: " << pass << "/25\n"; // Total passed validation score print karo
    std::ofstream bcsv("data/benchmark_metrics.csv");    // Scalability benchmark CSV file kholo
    bcsv << "target_tokens,avg_actual_tokens,iterations,postfix_avg_total_us,postfix_std_total_us,twostack_avg_total_us,twostack_std_total_us,postfix_avg_algo_us,postfix_std_algo_us,twostack_avg_algo_us,twostack_std_algo_us,postfix_avg_aux_elems,twostack_avg_aux_elems,postfix_avg_aux_bytes,twostack_avg_aux_bytes\n"; // Benchmark CSV header likho
    std::mt19937 rng(42); volatile double sink = 0;        // Fixed seed 42; volatile -O2 optimization rokne ke liye
    for (std::size_t n : {100, 500, 1000, 5000, 10000, 50000}) { // 6 token sizes benchmark karo
        std::vector<double> pt, tt, pa, ta, pe, te, pb, tb, ak; // 50 runs ki telemetry store karne vectors
        for (int it = 0; it < 50;) {                     // Har input size par 50 valid iterations chalao
            std::size_t tok = 0; std::string e = genExpr(n, rng, tok); calc::EvalMetrics m1, m2; // Random expression generate karo
            try { if (it % 2) { sink += calc::evaluateTwoStack(e, m2); sink += calc::evaluateInfixPostfix(e, m1); } else { sink += calc::evaluateInfixPostfix(e, m1); sink += calc::evaluateTwoStack(e, m2); } } catch (...) { continue; } // Alternating order se cache bias roko
            pt.push_back(m1.total_time_us); tt.push_back(m2.total_time_us); pa.push_back(m1.algo_time_us); ta.push_back(m2.algo_time_us); pe.push_back(m1.peak_aux_elements); te.push_back(m2.peak_aux_elements); pb.push_back(m1.peak_aux_bytes); tb.push_back(m2.peak_aux_bytes); ak.push_back(tok); ++it; // Dono runs ke timing aur memory metrics save karo
        }                                                // 50-iteration loop band
        double mp = avg(pt), mt = avg(tt), map = avg(pa), mat = avg(ta); // Mean runtimes calculate karo
        bcsv << std::fixed << std::setprecision(2) << n << "," << std::setprecision(1) << avg(ak) << ",50," << std::setprecision(2) << mp << "," << sd(pt, mp) << "," << mt << "," << sd(tt, mt) << "," << map << "," << sd(pa, map) << "," << mat << "," << sd(ta, mat) << "," << std::setprecision(1) << avg(pe) << "," << avg(te) << "," << avg(pb) << "," << avg(tb) << "\n"; // Summary row CSV mein likho
        std::cout << std::fixed << std::setprecision(2) << "N=" << std::setw(5) << n << " | PF: " << mp << " us (" << std::setprecision(1) << avg(pe) << " elems) | TS: " << std::setprecision(2) << mt << " us (" << std::setprecision(1) << avg(te) << " elems)\n"; // Console par benchmark summary print karo
    }                                                    // Token sizes loop band
    std::string deep = "1"; for (int i = 0; i < 2000; ++i) deep = "(" + deep + " + 1)"; // 2000-level deep worst-case test
    calc::EvalMetrics dm1, dm2; sink += calc::evaluateInfixPostfix(deep, dm1); sink += calc::evaluateTwoStack(deep, dm2); // Deep nesting worst-case memory benchmark karo
    std::cout << "Worst-Case Deep Nesting (depth=2000) | PF Aux: " << dm1.peak_aux_elements << " elems | TS Aux: " << dm2.peak_aux_elements << " elems\n"; // Worst-case auxiliary elements print karo
}                                                        // main function yahan band
