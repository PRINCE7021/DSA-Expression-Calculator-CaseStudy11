#include "evaluator.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct TestCase {
    int id;
    std::string category;
    std::string expression;
    bool expect_error;
    double expected_value;
    std::string expected_error_keyword;
};

std::string csvEscape(const std::string& s) {
    bool needs_quotes = false;
    for (std::size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == ',' || c == '"' || c == '\n' || c == '\r' || c == '\t') {
            needs_quotes = true;
            break;
        }
    }
    if (!needs_quotes) {
        return s;
    }
    std::string out = "\"";
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '"') {
            out += "\"\"";
        } else if (s[i] == '\n') {
            out += "\\n";
        } else if (s[i] == '\r') {
            out += "\\r";
        } else if (s[i] == '\t') {
            out += "\\t";
        } else {
            out += s[i];
        }
    }
    out += "\"";
    return out;
}

std::string formatDouble(double v) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(6) << v;
    std::string s = oss.str();
    std::size_t dot = s.find('.');
    if (dot != std::string::npos) {
        std::size_t last = s.find_last_not_of('0');
        if (last != std::string::npos && last > dot) {
            s.erase(last + 1);
        } else if (last == dot) {
            s.erase(dot);
        }
    }
    return s;
}

std::vector<TestCase> buildValidationSuite() {
    std::vector<TestCase> tests;
    tests.push_back({1,  "Basic Operations",      "12 + 8 - 4",                      false, 16.0,   ""});
    tests.push_back({2,  "Operator Precedence",   "2 + 3 * 4 - 6 / 2",               false, 11.0,   ""});
    tests.push_back({3,  "Left Associativity",    "20 - 5 - 3",                      false, 12.0,   ""});
    tests.push_back({4,  "Division Associativity","48 / 6 / 2",                      false, 4.0,    ""});
    tests.push_back({5,  "Parentheses Override",  "(2 + 3) * (4 - 1)",               false, 15.0,   ""});
    tests.push_back({6,  "Nested Parentheses",    "((((10 + 2) * 3) - 6) / (2 + 3))",false, 6.0,    ""});
    tests.push_back({7,  "Floating-Point & Multi","125.5 + 24.5 * 2.0 - 10.25 / 0.5",false, 154.0,  ""});
    tests.push_back({8,  "Floating Division",     "7 / 2 + 1 / 4",                   false, 3.75,   ""});
    tests.push_back({9,  "Arbitrary Whitespace",  "  \t 12  +  \n ( 8 * 3 ) - 4  ",  false, 32.0,   ""});
    tests.push_back({10, "Boundary Single Num",   "42",                              false, 42.0,   ""});
    tests.push_back({11, "Boundary Wrapped Num",  "((( 7.5 )))",                     false, 7.5,    ""});
    tests.push_back({12, "Long Chained Expr",
        "1 + 2 * 3 - 4 / 2 + 5 * 6 - 7 + 8 / 4 + 9 * 2 - 10 + 11 * 3 - 12 / 3 + 14 - 15 / 5 + 16 * 2 - 18",
        false, 92.0, ""});
    tests.push_back({13, "Deep Precedence Mix",   "100 - (20 + 30 * (2 + 1)) / 5",   false, 78.0,   ""});
    tests.push_back({14, "Direct Div By Zero",    "10 / 0",                          true,  0.0,    "Division by zero"});
    tests.push_back({15, "Computed Div By Zero",  "10 / (5 - 2 - 3)",                true,  0.0,    "Division by zero"});
    tests.push_back({16, "Float Cancel Div Zero", "25 / (0.1 + 0.2 - 0.3)",          true,  0.0,    "Division by zero"});
    tests.push_back({17, "Unbalanced Missing )",  "((2 + 3) * 4",                    true,  0.0,    "Unbalanced parentheses"});
    tests.push_back({18, "Unbalanced Extra )",    "2 + 3) * 4",                      true,  0.0,    "Unbalanced parentheses"});
    tests.push_back({19, "Empty Parentheses",     "5 + () * 2",                      true,  0.0,    "Empty parentheses"});
    tests.push_back({20, "Empty Input String",    "   \t  ",                         true,  0.0,    "Empty input"});
    tests.push_back({21, "Consecutive Operators", "5 + * 3",                         true,  0.0,    "Consecutive operators"});
    tests.push_back({22, "Missing Leading Opnd",  "* 5 + 2",                         true,  0.0,    "Missing operand"});
    tests.push_back({23, "Missing Trailing Opnd", "5 + 3 *",                         true,  0.0,    "Missing operand"});
    tests.push_back({24, "Invalid Character",     "5 + a * 2",                       true,  0.0,    "Invalid character"});
    tests.push_back({25, "Missing Operator",      "5 (2 + 3)",                       true,  0.0,    "Missing operator"});
    return tests;
}

bool containsSubstring(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

// Generates a valid random arithmetic expression with ~target_tokens (exact odd count near target)
// and moderate random parentheses nesting (up to depth 6).
std::string generateRandomExpression(std::size_t target_tokens, std::mt19937& rng,
                                     std::size_t& actual_tokens) {
    static const char ops[4] = {'+', '-', '*', '/'};
    std::uniform_int_distribution<int> op_dist(0, 3);
    std::uniform_int_distribution<int> int_dist(1, 99);
    std::uniform_int_distribution<int> dec_dist(1, 9);
    std::uniform_int_distribution<int> chance(0, 99);

    // Every valid binary infix expression with balanced parens has an odd token count.
    std::size_t desired = (target_tokens % 2 == 0) ? (target_tokens + 1) : target_tokens;
    std::ostringstream oss;
    std::size_t tokens_emitted = 0;
    int open_parens = 0;
    const int max_depth = 6;

    auto emitNumber = [&](bool avoid_small) {
        int val = avoid_small ? (int_dist(rng) + 5) : int_dist(rng);
        if (chance(rng) < 25) {
            oss << val << "." << dec_dist(rng);
        } else {
            oss << val;
        }
        ++tokens_emitted;
    };

    bool last_was_div = false;
    while (true) {
        // Remaining budget needed just to close existing parens and finish with a number:
        // At minimum: 1 number + open_parens closing parens.
        std::size_t min_to_close = 1 + static_cast<std::size_t>(open_parens);
        while (open_parens < max_depth &&
               tokens_emitted + min_to_close + 4 <= desired &&
               chance(rng) < 22) {
            oss << "( ";
            ++tokens_emitted;
            ++open_parens;
            min_to_close = 1 + static_cast<std::size_t>(open_parens);
        }

        emitNumber(last_was_div);
        last_was_div = false;

        // Close some open parens if enough room or if we must hit desired token count.
        while (open_parens > 0 &&
               (tokens_emitted + static_cast<std::size_t>(open_parens) >= desired ||
                chance(rng) < 30)) {
            oss << " )";
            ++tokens_emitted;
            --open_parens;
        }

        // Check if we can stop here or need another "op operand".
        if (open_parens == 0 && tokens_emitted + 2 > desired) {
            break;
        }
        if (tokens_emitted + static_cast<std::size_t>(open_parens) + 2 > desired) {
            while (open_parens > 0) {
                oss << " )";
                ++tokens_emitted;
                --open_parens;
            }
            break;
        }

        char op = ops[op_dist(rng)];
        oss << " " << op << " ";
        ++tokens_emitted;
        last_was_div = (op == '/');
    }

    actual_tokens = tokens_emitted;
    return oss.str();
}

struct Stats {
    double mean;
    double stddev;
};

Stats computeStats(const std::vector<double>& vals) {
    if (vals.empty()) {
        return {0.0, 0.0};
    }
    double sum = std::accumulate(vals.begin(), vals.end(), 0.0);
    double mean = sum / static_cast<double>(vals.size());
    double sq_sum = 0.0;
    for (std::size_t i = 0; i < vals.size(); ++i) {
        double diff = vals[i] - mean;
        sq_sum += diff * diff;
    }
    double stddev = std::sqrt(sq_sum / static_cast<double>(vals.size()));
    return {mean, stddev};
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 3 && std::string(argv[1]) == "--eval") {
        std::string expr = argv[2];
        calc::EvalMetrics m1, m2;
        try {
            double r1 = calc::evaluateInfixPostfix(expr, m1);
            double r2 = calc::evaluateTwoStack(expr, m2);
            std::cout << "Expression: " << expr << "\n";
            std::cout << "Approach 1 (Infix->Postfix): " << formatDouble(r1)
                      << " | total=" << m1.total_time_us << " us"
                      << " | aux_elems=" << m1.peak_aux_elements << "\n";
            std::cout << "Approach 2 (Two-Stack):      " << formatDouble(r2)
                      << " | total=" << m2.total_time_us << " us"
                      << " | aux_elems=" << m2.peak_aux_elements << "\n";
            return 0;
        } catch (const calc::ExpressionError& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    // -------------------------------------------------------------------------
    // PART 1: VALIDATION TEST SUITE (25 CASES)
    // -------------------------------------------------------------------------
    std::vector<TestCase> suite = buildValidationSuite();
    std::ofstream test_csv("data/test_results.csv");
    if (!test_csv) {
        std::cerr << "Failed to open data/test_results.csv for writing.\n";
        return 1;
    }

    test_csv << "test_id,category,expression,expected_status,expected_output,"
             << "postfix_status,postfix_output,twostack_status,twostack_output,"
             << "match_status,postfix_time_us,twostack_time_us,"
             << "postfix_aux_elems,twostack_aux_elems\n";

    int passed = 0;
    std::cout << "=== VALIDATION SUITE (" << suite.size() << " TEST CASES) ===\n";

    for (std::size_t i = 0; i < suite.size(); ++i) {
        const TestCase& tc = suite[i];
        calc::EvalMetrics m1, m2;

        std::string p_status, p_out;
        double p_val = 0.0;
        try {
            p_val = calc::evaluateInfixPostfix(tc.expression, m1);
            p_status = "OK";
            p_out = formatDouble(p_val);
        } catch (const calc::ExpressionError& e) {
            p_status = "ERROR";
            p_out = e.what();
        }

        std::string t_status, t_out;
        double t_val = 0.0;
        try {
            t_val = calc::evaluateTwoStack(tc.expression, m2);
            t_status = "OK";
            t_out = formatDouble(t_val);
        } catch (const calc::ExpressionError& e) {
            t_status = "ERROR";
            t_out = e.what();
        }

        bool ok = false;
        if (tc.expect_error) {
            ok = (p_status == "ERROR") && (t_status == "ERROR") &&
                 containsSubstring(p_out, tc.expected_error_keyword) &&
                 containsSubstring(t_out, tc.expected_error_keyword);
        } else {
            ok = (p_status == "OK") && (t_status == "OK") &&
                 (std::fabs(p_val - tc.expected_value) < 1e-6) &&
                 (std::fabs(t_val - tc.expected_value) < 1e-6);
        }

        if (ok) {
            ++passed;
        }

        std::string exp_status = tc.expect_error ? "ERROR" : "OK";
        std::string exp_output = tc.expect_error ? tc.expected_error_keyword : formatDouble(tc.expected_value);
        std::string match_str = ok ? "PASS" : "FAIL";

        test_csv << tc.id << ","
                 << csvEscape(tc.category) << ","
                 << csvEscape(tc.expression) << ","
                 << exp_status << ","
                 << csvEscape(exp_output) << ","
                 << p_status << ","
                 << csvEscape(p_out) << ","
                 << t_status << ","
                 << csvEscape(t_out) << ","
                 << match_str << ","
                 << std::fixed << std::setprecision(3) << m1.total_time_us << ","
                 << std::fixed << std::setprecision(3) << m2.total_time_us << ","
                 << m1.peak_aux_elements << ","
                 << m2.peak_aux_elements << "\n";

        std::cout << "[" << match_str << "] #" << std::setw(2) << tc.id << " ("
                  << tc.category << "): " << p_status << " -> " << p_out << "\n";
    }
    test_csv.close();

    std::cout << "Validation Passed: " << passed << "/" << suite.size() << "\n\n";
    if (passed != static_cast<int>(suite.size())) {
        std::cerr << "ERROR: Validation suite had failures!\n";
        return 1;
    }

    // -------------------------------------------------------------------------
    // PART 2: SCALABILITY BENCHMARK (N = 100..50000, 50 ITERATIONS EACH)
    // -------------------------------------------------------------------------
    const std::size_t sizes[] = {100, 500, 1000, 5000, 10000, 50000};
    const int num_sizes = 6;
    const int iterations = 50;

    std::mt19937 rng(42);
    volatile double prevent_opt = 0.0;

    std::ofstream bench_csv("data/benchmark_metrics.csv");
    if (!bench_csv) {
        std::cerr << "Failed to open data/benchmark_metrics.csv for writing.\n";
        return 1;
    }

    bench_csv << "target_tokens,avg_actual_tokens,iterations,"
              << "postfix_avg_total_us,postfix_std_total_us,"
              << "twostack_avg_total_us,twostack_std_total_us,"
              << "postfix_avg_algo_us,postfix_std_algo_us,"
              << "twostack_avg_algo_us,twostack_std_algo_us,"
              << "postfix_avg_aux_elems,twostack_avg_aux_elems,"
              << "postfix_avg_aux_bytes,twostack_avg_aux_bytes,"
              << "postfix_avg_op_stack,twostack_avg_op_stack,twostack_avg_val_stack\n";

    std::cout << "=== SCALABILITY BENCHMARK (50 iterations per size) ===\n";
    std::cout << std::left << std::setw(10) << "N_target"
              << std::setw(14) << "Postfix(us)"
              << std::setw(14) << "TwoStk(us)"
              << std::setw(15) << "PF_Algo(us)"
              << std::setw(15) << "TS_Algo(us)"
              << std::setw(14) << "PF_AuxElems"
              << std::setw(14) << "TS_AuxElems" << "\n";

    for (int s = 0; s < num_sizes; ++s) {
        std::size_t target_n = sizes[s];
        std::vector<double> pf_total, ts_total, pf_algo, ts_algo;
        double sum_actual_tokens = 0.0;
        double sum_pf_elems = 0.0, sum_ts_elems = 0.0;
        double sum_pf_bytes = 0.0, sum_ts_bytes = 0.0;
        double sum_pf_op = 0.0, sum_ts_op = 0.0, sum_ts_val = 0.0;

        // Warm-up run
        {
            std::size_t dummy_tok = 0;
            std::string wexpr = generateRandomExpression(target_n, rng, dummy_tok);
            calc::EvalMetrics wm1, wm2;
            try {
                prevent_opt += calc::evaluateInfixPostfix(wexpr, wm1);
                prevent_opt += calc::evaluateTwoStack(wexpr, wm2);
            } catch (const calc::ExpressionError&) {
            }
        }

        int collected = 0;
        while (collected < iterations) {
            std::size_t actual_tok = 0;
            std::string expr = generateRandomExpression(target_n, rng, actual_tok);

            calc::EvalMetrics m1, m2;
            double r1 = 0.0, r2 = 0.0;
            try {
                if (collected % 2 == 0) {
                    r1 = calc::evaluateInfixPostfix(expr, m1);
                    r2 = calc::evaluateTwoStack(expr, m2);
                } else {
                    r2 = calc::evaluateTwoStack(expr, m2);
                    r1 = calc::evaluateInfixPostfix(expr, m1);
                }
            } catch (const calc::MathError&) {
                // Regenerate if random subtraction happened to cancel to zero under '/'
                continue;
            }

            // Sanity verification: outputs of both approaches must agree (finite or matching overflow)
            if (std::isfinite(r1) && std::isfinite(r2)) {
                double diff = std::fabs(r1 - r2);
                double scale = std::max(1.0, std::max(std::fabs(r1), std::fabs(r2)));
                if (diff / scale > 1e-6) {
                    std::cerr << "Mismatch at N=" << target_n << ": r1=" << r1 << ", r2=" << r2 << "\n";
                    return 1;
                }
            }

            prevent_opt += (std::isfinite(r1) ? 1.0 : 0.0) + (std::isfinite(r2) ? 1.0 : 0.0);
            pf_total.push_back(m1.total_time_us);
            ts_total.push_back(m2.total_time_us);
            pf_algo.push_back(m1.algo_time_us);
            ts_algo.push_back(m2.algo_time_us);

            sum_actual_tokens += static_cast<double>(actual_tok);
            sum_pf_elems += static_cast<double>(m1.peak_aux_elements);
            sum_ts_elems += static_cast<double>(m2.peak_aux_elements);
            sum_pf_bytes += static_cast<double>(m1.peak_aux_bytes);
            sum_ts_bytes += static_cast<double>(m2.peak_aux_bytes);
            sum_pf_op += static_cast<double>(m1.max_op_stack);
            sum_ts_op += static_cast<double>(m2.max_op_stack);
            sum_ts_val += static_cast<double>(m2.max_val_stack);
            ++collected;
        }

        Stats s_pf_tot = computeStats(pf_total);
        Stats s_ts_tot = computeStats(ts_total);
        Stats s_pf_alg = computeStats(pf_algo);
        Stats s_ts_alg = computeStats(ts_algo);

        double inv_iter = 1.0 / static_cast<double>(iterations);
        double avg_tok = sum_actual_tokens * inv_iter;
        double avg_pf_elems = sum_pf_elems * inv_iter;
        double avg_ts_elems = sum_ts_elems * inv_iter;
        double avg_pf_bytes = sum_pf_bytes * inv_iter;
        double avg_ts_bytes = sum_ts_bytes * inv_iter;
        double avg_pf_op = sum_pf_op * inv_iter;
        double avg_ts_op = sum_ts_op * inv_iter;
        double avg_ts_val = sum_ts_val * inv_iter;

        bench_csv << target_n << ","
                  << std::fixed << std::setprecision(1) << avg_tok << ","
                  << iterations << ","
                  << std::setprecision(2) << s_pf_tot.mean << "," << s_pf_tot.stddev << ","
                  << s_ts_tot.mean << "," << s_ts_tot.stddev << ","
                  << s_pf_alg.mean << "," << s_pf_alg.stddev << ","
                  << s_ts_alg.mean << "," << s_ts_alg.stddev << ","
                  << std::setprecision(1) << avg_pf_elems << "," << avg_ts_elems << ","
                  << avg_pf_bytes << "," << avg_ts_bytes << ","
                  << avg_pf_op << "," << avg_ts_op << "," << avg_ts_val << "\n";

        std::cout << std::left << std::setw(10) << target_n
                  << std::setw(14) << std::fixed << std::setprecision(2) << s_pf_tot.mean
                  << std::setw(14) << s_ts_tot.mean
                  << std::setw(15) << s_pf_alg.mean
                  << std::setw(15) << s_ts_alg.mean
                  << std::setw(14) << std::setprecision(1) << avg_pf_elems
                  << std::setw(14) << avg_ts_elems << "\n";
    }

    bench_csv.close();
    (void)prevent_opt;
    std::cout << "\nExported data/test_results.csv and data/benchmark_metrics.csv\n";
    return 0;
}
