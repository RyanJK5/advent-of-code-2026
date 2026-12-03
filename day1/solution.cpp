#include <fstream>
#include <print>
#include <unordered_map>
#include <vector>
#include <limits>

int64_t solution(const std::vector<int>& input) {
    std::unordered_map<int64_t, int> freqs{};
    for (int i{}; i < static_cast<int>(input.size()); ++i) {
        ++freqs[input[i]];
    }
    
    auto top1 = (int64_t)std::numeric_limits<int>::max();
    auto top2 = top1;
    auto top3 = top1;
    freqs[top1] = top1;
    for (auto&& [val, freq] : freqs) {
        if (freq < freqs[top1]) {
            top3 = top2;
            top2 = top1;
            top1 = val;
        }
        else if (freq < freqs[top2]) {
            top3 = top2;
            top2 = val;
        } 
        else if (freq < freqs[top3]) {
            top3 = val;
        }
        std::println("{} {} {}", top1, top2, top3);
    }
    return top1 * top2 * top3;
}

int main() {
    std::ifstream istr{"input.txt"};
    std::vector<int> input{};
    int val;
    while (istr >> val) {
        input.push_back(val);
    }
    std::println("{}", solution(input));
}