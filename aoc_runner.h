#include <functional>
#include <iostream>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <array>
#include <map>
#include <unordered_map>
#include <algorithm>
#include "timer.h"

//
// template <typename S>
// // using ParsePtr = S(*)(const char*);
// using ParsePtr = std::function<S(const char*)>;
//
// template <typename S, typename Ret>
// // using PartPtr = Ret(*)(S);
// using PartPtr = std::function<Ret(S)>;

template<typename R>
struct AOCResult {
    R part1_result;
    R part2_result;
    float parse_time = 0;
    float part1_time = 0;
    float part2_time = 0;

    void print() const {
        std::cout << "Parse time: " << parse_time << " ms" << std::endl;
        std::cout << "Part 1: " << part1_result << "(" << part1_time << " ms)" << std::endl;
        std::cout << "Part 2: " << part2_result << "(" << part2_time << " ms)" << std::endl;
    }
};

template<typename R, typename S>
class AOCRunner {
    public:
        AOCRunner(
                const char* sample_path, 
                const char* input_path, 
                std::function<S(const char*)> parseFn, 
                std::function<R(S&)> part1Fn,
                std::function<R(S&)> part2Fn)
            :sample_path(sample_path), input_path(input_path), parseFn(parseFn), part1Fn(part1Fn), part2Fn(part2Fn)
        {}

        void run() const {
            run_sample();
            run_input();
            return;
        }

        void run_sample() const {
            std::cout << "\nrunning " << sample_path << std::endl;
            auto res_sample = run_file(sample_path);
            res_sample.print();
        }

        void run_input() const {
            std::cout << "\nrunning " << input_path << std::endl;
            auto res_input = run_file(input_path);
            res_input.print();
        }

    private:
        AOCResult<R> run_file(const char* filename) const {
            AOCResult<R> res;
            Timer timer;
            S data = parseFn(filename);
            res.parse_time = timer.elapsed_ms();

            timer.reset();
            res.part1_result = part1Fn(data);
            res.parse_time = timer.elapsed_ms();

            timer.reset();
            res.part2_result = part2Fn(data);
            res.part2_time = timer.elapsed_ms();
            return res;
        }

        const char* sample_path;
        const char* input_path;

        std::function<S(const char *)> parseFn;
        std::function<R(S&)> part1Fn;
        std::function<R(S&)> part2Fn;
};

