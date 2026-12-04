#include <stdexcept>
#include <fstream>
#include <string_view>
#include <vector>
#include <print>

bool matchPattern(std::string_view barcode, std::string& pattern) {
    for (int index = pattern.size(); index < (int)barcode.size(); ++index) {
        char& patternLetter = pattern[index % pattern.size()];
        const char barcodeLetter = barcode[index];
        if (barcodeLetter == '?') continue;

        if (patternLetter == '?') {
            patternLetter = barcodeLetter;
        } else if (patternLetter != barcodeLetter) {
            return false;
        }
    }
    return true;
}

int solution(std::string_view barcode) {
    for (int size{1}; size <= (int)barcode.size(); ++size) {
        std::string pattern(size, '?');
        for (int index{}; index < size; ++index) {
            pattern[index] = barcode[index];
        }
        
        if (matchPattern(barcode, pattern)) {
            return size;
        }
    }
    throw std::runtime_error{"Algorithm is incorrect"};
}

int main(int, char* argv[]) {
    std::ifstream istr{argv[1]};
    
    std::vector<std::string> input{};
    std::string line{};

    int total{};
    while (istr >> line) {
        total += solution(line);
        input.push_back(std::move(line));
    }
    std::println("Part 1: {}", total);

    std::string largeBarcode{};
    for (auto&& str : input) {
        largeBarcode += std::move(str);
    }
    std::println("Part 2: {}", solution(largeBarcode));
}