#include <cctype>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include "aoc_runner.h"

struct Lists {
    std::vector<int> left;
    std::vector<int> right;
};

Lists parse_lists(const char* filename) {
    Lists lists;
    std::ifstream fs(filename);
    std::string buf;
    buf.reserve(32);
    std::string buf2;
    buf.reserve(2);
    while (std::getline(fs, buf)) {
        std::stringstream ss(buf);
        int count = 0;
        while(std::getline(ss, buf2, ' ')) {
            char c = buf2[0];
            if (std::isdigit(c)) {
                std::stringstream ss2(buf2);
                int num = 0;
                ss2 >> num;
                if (count == 0) {
                    lists.left.push_back(num);
                    count++;
                }
                else if (count == 1) {
                    lists.right.push_back(num);
                    count++;
                }
                else {
                    std::cout << "Unexpected token" << std::endl;
                }

            }
        }
    }
    return lists;
}

uint64_t part1(Lists& lists) {
    std::sort(lists.left.begin(), lists.left.end());
    std::sort(lists.right.begin(), lists.right.end());
    if (lists.left.size() != lists.right.size()) {
        std::cout << "List sizes are different!" << std::endl;
    }

    uint64_t result = 0;
    for (size_t i = 0; i < lists.right.size(); i++) {
        result += std::abs(lists.left[i] - lists.right[i]);
    }
    return result;
}

uint64_t part2(Lists& lists) {
    uint64_t result = 0;
    for (auto& target : lists.left) {
        result += target * std::count(lists.right.begin(), lists.right.end(), target);
    }

    return result;
}

int main() {
    AOCRunner<uint64_t, Lists> runner(
            "inputs/01sample.txt", 
            "inputs/01.txt", 
            &parse_lists, 
            &part1,
            &part2);
    runner.run();
}
