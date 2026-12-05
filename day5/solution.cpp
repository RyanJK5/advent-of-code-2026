#include <algorithm>
#include <fstream>
#include <print>
#include <string_view>
#include <set>
#include <unordered_set>
#include <vector>

using Buttons = std::vector<std::string>;

int replace(int current, std::string_view from, std::string_view to) {
    const auto str = std::to_string(current);

    std::string result{};
    std::size_t index{};
    while (index < str.size()) {
        const auto next = std::min(str.size(), str.find(from, index));
        result += str.substr(index, next - index);
        if (next != str.size()) result += to;
        
        index = next + from.size();
    }

    return std::stoi(result);
}

int toOctal(int current) {
    int result{};
    int place{1};
    while (current != 0) {
        const int digit = current % 8;
        result += digit * place;
        
        place *= 10;
        current /= 8;
    }

    return result;
}

int applyButton(const std::string& button, int current) {
    if (button[0] == '*') {
        return current * std::stoi(button.substr(1));
    } else if (button[0] == '/') {
        return current / std::stoi(button.substr(1));
    } else if (auto index = button.find("->"); index != std::string::npos) {
        const auto from = button.substr(0, index);
        const auto to = button.substr(index + 2);
        return replace(current, from, to);
    } else if (button == "oct") {
        return toOctal(current);
    } else if (button == "bksp") {
        return current / 10;
    } else if (std::isdigit(button[0])) {
        const int digit = button[0] - '0';
        return current * 10 + digit;
    } else {
        throw std::invalid_argument{"invalid button"};
    }
}

class SolverPart1 {
public:
    SolverPart1(const Buttons& options) : buttons(options) {}

    int solve() {
        solve(0, 0, 0);
        return std::ranges::fold_left(seen, 0, std::plus{});
    }
private:
    void solve(std::size_t index, int depth, int current) {
        if (depth == 3 || index == buttons.size()) {
            seen.insert(current);
            return;
        } 

        solve(index + 1, depth, current);
        solve(0, depth + 1, applyButton(buttons[index], current));
    }
    
    std::unordered_set<int> seen;
    const Buttons& buttons;
};

class SolverPart2 {
public:
    SolverPart2(const Buttons& options) : buttons(options) {}

    int solve() {
        explore(0);
        return total;
    }
private:
    void explore(int current) {
        if (current > 9999) return;

        auto [_, notSeen] = seen.insert(current);
        if (!notSeen) return;
        total += current;
        
        for (std::size_t next{}; next < buttons.size(); ++next) {
            explore(applyButton(buttons[next], current));
        }
    }

    int total{};
    std::unordered_set<int> seen;
    const Buttons& buttons;
};

int main(int, char* argv[]) {
    std::ifstream istr{argv[1]};
    Buttons input{};
    std::string button{};
    while (istr >> button) {
        input.push_back(button.substr(1, button.size() - 2));
    }

    std::println("Part 1: {}", SolverPart1{input}.solve());
    std::println("Part 1: {}", SolverPart2{input}.solve());
}