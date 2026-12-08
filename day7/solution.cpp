#include <fstream>
#include <print>
#include <queue>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

using Name = std::string;

struct Pos { int x; int y; };
struct Delta { Name source; int dx; int dy; };
struct Between { Name a; Name b; };
using Info = std::variant<Pos, Delta, Between>;

using AdjList = std::unordered_map<Name, std::vector<Name>>;

Pos parsePosition(const std::string& posStr) {
    const auto commaIndex = posStr.find(',');
    const int x = std::stoi(posStr.substr(0, commaIndex));
    const int y = std::stoi(posStr.substr(commaIndex + 1));
    return {x, y};
}

class Solver {
public:
    Solver(std::ifstream& istr) {
        Name name{};
        while (istr >> name) {
            std::string thirdWord{};
            istr >> thirdWord >> thirdWord;

            if (thirdWord == "at") {
                std::string posStr{};
                istr >> posStr;
                positions[name] = parsePosition(posStr);

                inDegrees[name];
            } else if (thirdWord == "between") {
                Between info;
                istr >> info.a >> info.b >> info.b;
                positions[name] = info;

                inDegrees[name] += 2;
                adjList[info.a].push_back(name);
                adjList[info.b].push_back(name);
            } else { // thirdWord is delta
                const auto delta = parsePosition(thirdWord);
                Name other{};
                istr >> other >> other;
                positions[name] = Delta{.source = other, .dx = delta.x, .dy = delta.y};

                ++inDegrees[name];
                adjList[other].push_back(name);
            }
        }
    }

    Pos solvePart1() {
        std::queue<Name> toProcess{};
        for (auto&& [name, inDegree] : inDegrees) {
            if (inDegree == 0) toProcess.push(name);
        }

        while (!toProcess.empty()) {
            const auto front = std::move(toProcess.front());
            toProcess.pop();

            const auto itr = positions.find(front);
            if (auto* delta = std::get_if<Delta>(&itr->second)) {
                const auto sourcePos = std::get<Pos>(positions.at(delta->source));
                itr->second = Pos{sourcePos.x + delta->dx, sourcePos.y + delta->dy};
            }
            else if (auto* btwn = std::get_if<Between>(&itr->second)) {
                const auto aPos = std::get<Pos>(positions.at(btwn->a));
                const auto bPos = std::get<Pos>(positions.at(btwn->b));
                itr->second = Pos{(aPos.x + bPos.x) / 2, (aPos.y + bPos.y) / 2};
            }

            for (auto&& neighbor : adjList[front]) {
                --inDegrees[neighbor];
                if (inDegrees[neighbor] == 0) {
                    toProcess.push(neighbor);
                }
            }
        }

        return std::get<Pos>(positions.at("SHOVEL"));
    }
private:
    std::unordered_map<Name, Info> positions{};
    std::unordered_map<Name, int> inDegrees{};
    AdjList adjList{};
};

int main(int, char* argv[]) {
    std::ifstream istr{argv[1]};
    
    const auto pos = Solver{istr}.solvePart1();
    std::println("Part 1: {},{}", pos.x, pos.y);
}