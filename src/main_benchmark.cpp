#include "evaluator.hpp"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>

namespace {
struct TestCase { int id; const char *cat, *expr; bool isErr; double val; const char* key; };
std::string csvEscape(const std::string& s) {
    std::string out = "\"";
    for (char c : s) out += (c == '"') ? "\"\"" : (c == '\n') ? "\\n" : (c == '\t') ? "\\t" : std::string(1, c);
    return out + "\"";
}
// [Hinglish] TestCase struct validation inputs store karta hai aur csvEscape() commas/tabs/newlines ko safe CSV text banata hai.

std::string buildRandomExpr(std::size_t target, std::mt19937& rng, std::size_t& actual) {
    const char ops[] = {'+', '-', '*', '/'};
    std::uniform_int_distribution<int> opD(0, 3), numD(1, 99), pct(0, 99);
    std::size_t goal = target | 1; std::ostringstream os; actual = 0; int open = 0; bool afterDiv = false;
    while (true) {
        while (open < 6 && actual + open + 5 <= goal && pct(rng) < 22) { os << "( "; ++actual; ++open; }
        os << (afterDiv ? numD(rng) + 5 : numD(rng)) << (pct(rng) < 25 ? ".5" : ""); ++actual; afterDiv = false;
        while (open > 0 && (actual + open >= goal || pct(rng) < 30)) { os << " )"; ++actual; --open; }
        if (actual + open + 2 > goal) { while (open-- > 0) { os << " )"; ++actual; } break; }
        char op = ops[opD(rng)]; os << ' ' << op << ' '; ++actual; afterDiv = (op == '/');
    }
    return os.str();
}
// [Hinglish] Deterministic generator (seed 42): N tokens ka valid random infix expression banata hai (decimals + max depth-6 parens).

double mean(const std::vector<double>& v) { double s = 0; for (double x : v) s += x; return s / v.size(); }
double stddev(const std::vector<double>& v, double m) { double s = 0; for (double x : v) s += (x - m) * (x - m); return std::sqrt(s / v.size()); }
// [Hinglish] 50 benchmark runs ka average (mean) aur spread (standard deviation) nikalne ke helpers.
}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 3 && std::string(argv[1]) == "--eval") {
        try {
            calc::EvalMetrics m1, m2;
            std::cout << "Postfix: " << calc::evaluateInfixPostfix(argv[2], m1) << " (" << m1.total_time_us << " us)\n"
                      << "TwoStk : " << calc::evaluateTwoStack(argv[2], m2) << " (" << m2.total_time_us << " us)\n";
            return 0;
        } catch (const std::exception& e) { std::cerr << e.what() << "\n"; return 1; }
    }
    // [Hinglish] CLI mode (--eval "expr"): viva demo mein koi bhi custom expression turant run karke dono results dikhane ke liye.

    const TestCase tests[] = {
        {1,"Basic Operations","12 + 8 - 4",0,16,""}, {2,"Operator Precedence","2 + 3 * 4 - 6 / 2",0,11,""}, {3,"Left Associativity","20 - 5 - 3",0,12,""},
        {4,"Division Associativity","48 / 6 / 2",0,4,""}, {5,"Parentheses Override","(2 + 3) * (4 - 1)",0,15,""}, {6,"Nested Parentheses","((((10 + 2) * 3) - 6) / (2 + 3))",0,6,""},
        {7,"Floating-Point & Multi","125.5 + 24.5 * 2.0 - 10.25 / 0.5",0,154,""}, {8,"Floating Division","7 / 2 + 1 / 4",0,3.75,""}, {9,"Arbitrary Whitespace","  \t 12  +  \n ( 8 * 3 ) - 4  ",0,32,""},
        {10,"Boundary Single Num","42",0,42,""}, {11,"Boundary Wrapped Num","((( 7.5 )))",0,7.5,""}, {12,"Long Chained Expr","1 + 2 * 3 - 4 / 2 + 5 * 6 - 7 + 8 / 4 + 9 * 2 - 10 + 11 * 3 - 12 / 3 + 14 - 15 / 5 + 16 * 2 - 18",0,92,""},
        {13,"Deep Precedence Mix","100 - (20 + 30 * (2 + 1)) / 5",0,78,""}, {14,"Direct Div By Zero","10 / 0",1,0,"Division by zero"}, {15,"Computed Div By Zero","10 / (5 - 2 - 3)",1,0,"Division by zero"},
        {16,"Float Cancel Div Zero","25 / (0.1 + 0.2 - 0.3)",1,0,"Division by zero"}, {17,"Unbalanced Missing )","((2 + 3) * 4",1,0,"Unbalanced parentheses"}, {18,"Unbalanced Extra )","2 + 3) * 4",1,0,"Unbalanced parentheses"},
        {19,"Empty Parentheses","5 + () * 2",1,0,"Empty parentheses"}, {20,"Empty Input String","   \t  ",1,0,"Empty input"}, {21,"Consecutive Operators","5 + * 3",1,0,"Consecutive operators"},
        {22,"Missing Leading Opnd","* 5 + 2",1,0,"Missing operand"}, {23,"Missing Trailing Opnd","5 + 3 *",1,0,"Missing operand"}, {24,"Invalid Character","5 + a * 2",1,0,"Invalid character"},
        {25,"Missing Operator","5 (2 + 3)",1,0,"Missing operator"}
    };
    // [Hinglish] 25 validation test cases: precedence, left-associativity, nested brackets, decimals, single numbers, div-by-zero, aur malformed errors.

    std::ofstream tcsv("data/test_results.csv");
    tcsv << "test_id,category,expression,expected_status,expected_output,postfix_status,postfix_output,twostack_status,twostack_output,match_status,postfix_time_us,twostack_time_us,postfix_aux_elems,twostack_aux_elems\n";
    int pass = 0;
    for (const auto& t : tests) {
        calc::EvalMetrics m1, m2; std::string s1 = "OK", s2 = "OK", o1, o2; double v1 = 0, v2 = 0;
        try { v1 = calc::evaluateInfixPostfix(t.expr, m1); std::ostringstream ss; ss << v1; o1 = ss.str(); } catch (const std::exception& e) { s1 = "ERROR"; o1 = e.what(); }
        try { v2 = calc::evaluateTwoStack(t.expr, m2); std::ostringstream ss; ss << v2; o2 = ss.str(); } catch (const std::exception& e) { s2 = "ERROR"; o2 = e.what(); }
        bool ok = t.isErr ? (s1 == "ERROR" && s2 == "ERROR" && o1.find(t.key) != std::string::npos && o2.find(t.key) != std::string::npos)
                          : (s1 == "OK" && s2 == "OK" && std::fabs(v1 - t.val) < 1e-6 && std::fabs(v2 - t.val) < 1e-6);
        pass += ok; std::ostringstream ex; if (t.isErr) ex << t.key; else ex << t.val;
        tcsv << t.id << "," << csvEscape(t.cat) << "," << csvEscape(t.expr) << "," << (t.isErr ? "ERROR" : "OK") << "," << csvEscape(ex.str()) << "," << s1 << "," << csvEscape(o1) << "," << s2 << "," << csvEscape(o2) << "," << (ok ? "PASS" : "FAIL") << "," << m1.total_time_us << "," << m2.total_time_us << "," << m1.peak_aux_elements << "," << m2.peak_aux_elements << "\n";
    }
    std::cout << "Validation Passed: " << pass << "/25\n";
    // [Hinglish] Har test ko dono approaches par run karke 100% parity verify karta hai aur results data/test_results.csv mein export karta hai.

    std::ofstream bcsv("data/benchmark_metrics.csv");
    bcsv << "target_tokens,avg_actual_tokens,iterations,postfix_avg_total_us,postfix_std_total_us,twostack_avg_total_us,twostack_std_total_us,postfix_avg_algo_us,postfix_std_algo_us,twostack_avg_algo_us,twostack_std_algo_us,postfix_avg_aux_elems,twostack_avg_aux_elems,postfix_avg_aux_bytes,twostack_avg_aux_bytes\n";
    std::mt19937 rng(42); volatile double sink = 0;
    for (std::size_t n : {100, 500, 1000, 5000, 10000, 50000}) {
        std::vector<double> pt, tt, pa, ta, pe, te, pb, tb, ak;
        for (int it = 0; it < 50;) {
            std::size_t tok = 0; std::string e = buildRandomExpr(n, rng, tok); calc::EvalMetrics m1, m2;
            try { if (it % 2) { sink += calc::evaluateTwoStack(e, m2); sink += calc::evaluateInfixPostfix(e, m1); } else { sink += calc::evaluateInfixPostfix(e, m1); sink += calc::evaluateTwoStack(e, m2); } } catch (...) { continue; }
            pt.push_back(m1.total_time_us); tt.push_back(m2.total_time_us); pa.push_back(m1.algo_time_us); ta.push_back(m2.algo_time_us);
            pe.push_back(m1.peak_aux_elements); te.push_back(m2.peak_aux_elements); pb.push_back(m1.peak_aux_bytes); tb.push_back(m2.peak_aux_bytes); ak.push_back(tok); ++it;
        }
        double mp = mean(pt), mt = mean(tt), map = mean(pa), mat = mean(ta);
        bcsv << std::fixed << std::setprecision(2) << n << "," << std::setprecision(1) << mean(ak) << ",50," << std::setprecision(2) << mp << "," << stddev(pt, mp) << "," << mt << "," << stddev(tt, mt) << "," << map << "," << stddev(pa, map) << "," << mat << "," << stddev(ta, mat) << "," << std::setprecision(1) << mean(pe) << "," << mean(te) << "," << mean(pb) << "," << mean(tb) << "\n";
        std::cout << std::fixed << std::setprecision(2) << "N=" << std::setw(5) << n << " | PF: " << mp << " us (" << std::setprecision(1) << mean(pe) << " elems) | TS: " << std::setprecision(2) << mt << " us (" << std::setprecision(1) << mean(te) << " elems)\n";
    }
    // [Hinglish] N=100 se 50,000 tokens par 50-50 runs chalake average runtime/memory export karta hai; alternating order cache bias hatata hai.

    std::string deep = "1"; for (int i = 0; i < 2000; ++i) deep = "(" + deep + " + 1)";
    calc::EvalMetrics dm1, dm2; sink += calc::evaluateInfixPostfix(deep, dm1); sink += calc::evaluateTwoStack(deep, dm2);
    std::cout << "Worst-Case Deep Nesting (depth=2000, ~10k tokens) | PF Aux: " << dm1.peak_aux_elements << " elems | TS Aux: " << dm2.peak_aux_elements << " elems\n";
    // [Hinglish] Adversarial stress test: agar brackets 2000 level deep nested hon, toh Approach 2 bhi O(n) worst-case memory use karta hai.
    return 0;
}
