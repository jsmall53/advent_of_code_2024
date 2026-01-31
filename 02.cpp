#include "aoc_runner.h"
#include <algorithm>
#include <cassert>
#include <sstream>

#define MAX_FLOORS 8

bool check_pair(int floor1, int floor2, bool dir) {
    int diff = floor2 - floor1;
    if ((diff < 0) != dir)
        return false;

    if (diff == 0 || std::abs(diff) > 3)
        return false;
    return true;
}

void calc_diffs(const std::vector<int>& list, std::vector<int>& out_diffs) {
    out_diffs.clear();
    auto it = list.begin();
    auto prev = it;
    it++;
    for (; it != list.end(); it++) {
        out_diffs.push_back(*it - *prev);
        prev = it;
    }
}

bool safe_impl(const std::vector<int>& list) {
    bool dir = (list[1] - list[0]) < 0;
    for (int i = 1; i < list.size(); i++) {
        if (!check_pair(list[i - 1], list[i], dir)) {
            return false;
        }
    }

    return true;
}

bool safe_impl2(const std::vector<int>& list) {
    std::vector<int> diffs;
    diffs.reserve(list.size() - 1);
    calc_diffs(list, diffs);
    if (!std::all_of(diffs.begin(), diffs.end(), [](int d) { return d < 0; }) &&
            !std::all_of(diffs.begin(), diffs.end(), [](int d) { return d > 0; })) {
        // std::cout << "Diffs don't match direction" << std::endl;
        return false;
    }

    if (std::any_of(diffs.begin(), diffs.end(), [](int d) { 
                // std::cout << std::abs(d) << " ";
                return std::abs(d) > 3; })) {
        // std::cout << "Diff magnitude too large" << std::endl;
        return false;
    }
    // std::cout << "Elevator is safe" << std::endl;
    return true;
}

struct Report {
    std::vector<int> floors;

    Report() { floors.reserve(MAX_FLOORS); }

    void print_floors(const char* msg=nullptr) const {
        for (auto it = floors.begin(); it != floors.end(); it++) {
            std::cout << *it << " ";
        }
        if (msg != nullptr) {
            std::cout << msg;
        }
        std::cout << std::endl;
    }

    bool safe() const {
        return safe_impl2(floors);
    }

    bool safe_brute_force() {
        if (safe())
            return true;

        std::vector<int> copy = floors;
        for (int i = 0; i < floors.size(); i++) {
            floors.erase(floors.begin() + i);
            if (safe()) {
                return true;
            }
            floors = copy;
        }
        return safe();
    }
};

using Reports = std::vector<Report>;

Reports parse(const char* filename) {
    Reports reports;
    reports.reserve(1000);
    std::ifstream fs(filename);
    std::string buf;
    buf.reserve(64);
    std::string buf2;
    buf.reserve(8);
    while (std::getline(fs, buf)) {
        Report report;
        std::stringstream ss(buf);
        while (std::getline(ss, buf2, ' ')) {
            std::stringstream ss2(buf2);
            int floor = 0;
            ss2 >> floor;
            report.floors.push_back(floor);
        }
        reports.push_back(std::move(report));
    }

    return std::move(reports);
}

uint64_t part1(Reports& data) {
    uint64_t res = 0;
    for (auto& report : data) {
        res += report.safe();
    }
    return res;
}

// 301 too low
// 304 too low.
// 310 too low.
uint64_t part2(Reports& data) {
    uint64_t res = 0;
    for (auto& report : data) {
        if (!report.safe()) {
            bool safe = report.safe_brute_force();
            res += (uint64_t)safe;
        } else {
            res++;
        }
    }
    return res;
}

int main() {
    AOCRunner<uint64_t, Reports> aoc(
            "inputs/02sample.txt",
            "inputs/02.txt",
            &parse,
            &part1,
            &part2
            );
    // aoc.run_sample();
    aoc.run();

    //
    //
}

