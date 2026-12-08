#include "part1.hpp"
#include "part2.hpp"

int main(int, char* argv[]) {
    // {
    //     std::ifstream istr{argv[1]};
    //     const auto part1 = SolverPart1{istr}.solve();
    //     std::println("Part 1: {},{}", part1.x, part1.y);
    // }

    {
        std::ifstream istr{argv[1]};
        const auto part2 = SolverPart2{istr}.solve();
        std::println("Part 2: {},{}", part2.x, part2.y);
    }
}