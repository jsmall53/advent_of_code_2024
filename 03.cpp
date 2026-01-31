#include "aoc_runner.h"
#include <cctype>
#include <cassert>

struct expr_mul {
    uint64_t x = 0;
    uint64_t y = 0;
    bool enabled;

    expr_mul(uint64_t x, uint64_t y, bool enabled=true)
        :x(x), y(y), enabled(enabled) { }

    uint64_t result() const {
        return x * y;
    }
};

bool expect_token(char token, std::string::iterator& it) {
    return *it++ == token;
}

bool expect_keyword(const char* keyword, std::string::iterator& it) {
    while (*keyword != '\0') {
        if (*it++ != *keyword++) {
            return false;
        }
    }
    return true;
}

bool match_keyword(const char* keyword, std::string::iterator it) {
    while (*keyword != '\0') {
        if (*it++ != *keyword++) {
            return false;
        }
    }
    return true;
}


uint64_t parse_int(std::string::iterator& it) {
    uint64_t val = 0;
    int n_digits = 0;
    while (std::isdigit(*it)) {
        val = val * 10 + (*it - '0');
        n_digits++;
        it++;
    }

    if (n_digits > 3 || n_digits < 1) {
        std::cout << "X NUMBER OUT OF RANGE" << std::endl;
        assert(false);
    }
    return val;
}

enum CondExpr {
    CondExpr_NONE,
    CondExpr_DO,
    CondExpr_DONT,
};

std::vector<expr_mul> parse(const char* filename) {
    std::ifstream fs(filename);
    std::stringstream ss;
    ss << fs.rdbuf();
    fs.close();
    std::string buf = ss.str();
    auto it = buf.begin();
    std::vector<expr_mul> exprs;
    exprs.reserve(64);
    CondExpr cond_expr = CondExpr_NONE;
    while (it != buf.end()) {
        if (match_keyword("mul", it)) {
            it += 3;
            if (!expect_token('(', it)) {
                continue;
            }

            // Parse first number;
            uint64_t val1 = 0;
            if (std::isdigit(*it)) {
                val1 = parse_int(it);
            } else {
                it++;
                continue;
            }

            if (!expect_token(',', it)) {
                continue;
            }

            // Parse second number
            uint64_t val2 = 0;
            if (std::isdigit(*it)) {
                val2 = parse_int(it);
            } else {
                it++;
                continue;
            }

            if (!expect_token(')', it)) {
                continue;
            }
            bool enabled = cond_expr != CondExpr_DONT;
            exprs.emplace_back(val1, val2, enabled);
        } else if (match_keyword("don't", it)) { // I think this is ok?
            cond_expr = CondExpr_DONT;
            it += 7;
        } else if (match_keyword("do()", it)) {
            cond_expr = CondExpr_DO;
            it += 4;
        } else {
            it++;
        }
    }
    return std::move(exprs);
}

uint64_t part1(const std::vector<expr_mul>& exprs) {
    uint64_t sum = 0;
    for (auto& expr : exprs) {
        sum += expr.result();
    }
    return sum;
}

uint64_t part2(const std::vector<expr_mul>& exprs) {
    uint64_t sum = 0;
    for (auto& expr : exprs) {
        if (expr.enabled)
            sum += expr.result();
    }
    return sum;
}

int main() {
    AOCRunner<uint64_t, std::vector<expr_mul>> aoc(
            "inputs/03sample.txt",
            "inputs/03.txt",
            &parse,
            &part1,
            &part2
            );
    aoc.run_sample();
    aoc.run_input();
}
