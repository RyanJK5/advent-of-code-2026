#include <fstream>
#include <string_view>
#include <vector>
#include <print>

using Grid = std::vector<std::string>;

int solution(const Grid& grid) {
    const int rows = grid.size();
    const int cols = grid[0].size();

    int total{};
    for (int row{}; row < rows; ++row) {
        for (int col{}; col < cols; ++col) {
            int size{1};
            while (row + size < rows && col + size < cols) {
                for (int rot = 0; rot < size; ++rot) {
                    if (
                        grid[row][col + rot] == '#' &&
                        grid[row + rot][col + size] == '#' &&
                        grid[row + size - rot][col] == '#' &&
                        grid[row + size][col + size - rot] == '#'
                    ) {
                        ++total;
                    }
                }
                ++size;
            }
        }
    }

    return total;
}

int main(int, char* argv[]) {
    std::ifstream istr{argv[1]};
    Grid input{};
    std::string line{};
    while (istr >> line) {
        input.push_back(line);
    }
    std::println("{}", solution(input));
}