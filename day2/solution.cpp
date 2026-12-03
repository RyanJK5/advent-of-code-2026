#include <array>
#include <fstream>
#include <print>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <limits>

int idFor(char color) {
    switch (color) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: throw std::invalid_argument{"not roygbiv"};
    }
}

char letterFor(int id) {
    switch (id) {
        case 0: return 'r';
        case 1: return 'o';
        case 2: return 'y';
        case 3: return 'g';
        case 4: return 'b';
        case 5: return 'v';
        default: throw std::invalid_argument{"not roygbiv"};
    }
}

// roygbvroygbv

int solution(std::string_view input) {
    constexpr int count = 6;
    std::array<int, count> freqs{};
    for (const char color : input) {
        ++freqs[idFor(color)];
    }

    int prev{};
    int current{};
    int total{};
    do {
        if (freqs[current] != 0) {
            total += freqs[current] * count;
            
            prev = current;
            freqs[current] = 0;
        }
        
        if (current == 0) current = count - 1;
        else --current;
        
        if (freqs[current] != 0) {
            int change = (current < prev)
                ? current + count - prev
                : current - prev;
            total += change;
            prev = current;
            --freqs[current];
        }
        
    } while (current != 0);

    return total;
}

int main(int, char* argv[]) {
    std::ifstream istr{argv[1]};
    std::string input{};
    istr >> input;
    std::println("{}", solution(input));
}