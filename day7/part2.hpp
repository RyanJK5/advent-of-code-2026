// DOES NOT WORK

#pragma once

#include "part1.hpp"
#include <ranges>
#include <list>

using DependentInfo = std::variant<Delta, Between>;

constexpr inline auto target = "X";

class SolverPart2 {
public:
    SolverPart2(std::ifstream& istr) {
        Name name{};
        while (istr >> name) {
            std::string thirdWord{};
            istr >> thirdWord >> thirdWord;

            if (thirdWord == "at") {
                std::string posStr{};
                istr >> posStr;
                positions[name] = parsePosition(posStr);
            } else if (thirdWord == "between") {
                Between info;
                istr >> info.a >> info.b >> info.b;
                remaining.push_back({name, info});
            } else { // thirdWord is delta
                const auto delta = parsePosition(thirdWord);
                Name other{};
                istr >> other >> other;
                remaining.push_back({name, Delta{.source = other, .dx = delta.x, .dy = delta.y}});
            }
        }
    }

    Pos solve() {
        while (!positions.contains(target)) {
            std::println("{}", std::views::keys(remaining));
            auto itr = remaining.begin();
            while (itr != remaining.end()) {
                auto&& [name, value] = *itr;

                if (auto* delta = std::get_if<Delta>(&value)) {
                    if (auto posItr = positions.find(delta->source); posItr != positions.end()) {
                        positions[name] = Pos{
                            posItr->second.x + delta->dx, 
                            posItr->second.y + delta->dy
                        };
                        std::println("Added {}", name);
                        itr = remaining.erase(itr);
                        continue;
                    }
                    else if (auto posItr = positions.find(name); posItr != positions.end()) {
                        positions[delta->source] = Pos{
                            posItr->second.x - delta->dx,
                            posItr->second.y - delta->dy
                        };
                        std::println("Added {}", delta->source);
                        itr = remaining.erase(itr);
                        continue;
                    }

                } else if (auto* btwn = std::get_if<Between>(&value)) {
                    auto aItr = positions.find(btwn->a);
                    auto bItr = positions.find(btwn->b);
                    auto thisItr = positions.find(name);

                    if (aItr != positions.end() && bItr != positions.end()) {
                        positions[name] = Pos{
                            (aItr->second.x + bItr->second.x) / 2,
                            (aItr->second.y + bItr->second.y) / 2
                        };
                        std::println("Added {}", name);
                        itr = remaining.erase(itr);
                        continue;
                    }
                    else if (bItr != positions.end() && thisItr != positions.end()) {
                        positions[btwn->a] = Pos{
                            2 * thisItr->second.x - bItr->second.x,
                            2 * thisItr->second.y - bItr->second.y
                        };
                        std::println("Added {}", btwn->a);
                        itr = remaining.erase(itr);
                        continue;
                    }
                    else if (aItr != positions.end() && thisItr != positions.end()) {
                        positions[btwn->b] = Pos{
                            2 * thisItr->second.x - aItr->second.x,
                            2 * thisItr->second.y - aItr->second.y
                        };
                        std::println("Added {}", btwn->b);
                        itr = remaining.erase(itr);
                        continue;
                    }
                }

                ++itr;
            }
        }

        return positions.at(target);
    }
private:
    std::unordered_map<Name, Pos> positions{};
    std::list<std::pair<Name, DependentInfo>> remaining{};
};
