#include "aoc_runner.h"

struct Data {

};

Data parse(const char* filename) {
    Data data;
    return data;
}

uint64_t part1(Data& data) {
    return 0;
}

uint64_t part2(Data& data) {
    return 0;
}

int main() {
    AOCRunner<uint64_t, Data> aoc(
            "inputs/02sample.txt",
            "inputs/02.txt",
            &parse,
            &part1,
            &part2
            );

}

