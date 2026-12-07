#include <algorithm>
#include <cmath>
#include <fstream>
#include <print>
#include <string_view>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>

/*
5 + 4 - 1 = 8
. . . . .
. . . . .
. . . . .
. . . . .
. . . . .

*/

using AdjList = std::unordered_map<int, std::unordered_set<int>>;

class SolverPart1 {
public:
    SolverPart1(const AdjList& adjList) : adjList(adjList) {}

    int solve() const {
        const int initial = findCorner();

        const auto edge = buildEdge(initial);
        
        const int sideLength = std::ceil(edge.size() / 4.0);
        
        const int start1 = sideLength / 2;
        const int start2 = (sideLength - 1) * 2 + sideLength / 2;
        
        const std::unordered_set<int> bfs1{std::from_range, 
            frontierAtDepth(edge[start1], sideLength / 2)};
        
        const auto bfs2{frontierAtDepth(edge[start2], sideLength / 2)};

        for (const int num : bfs2) {
            if (bfs1.contains(num)) return num;
        }
        return -1;
    }
private:
    int findCorner() const {
        int corner{-1};
        for (auto&& [node, neighbors] : adjList) {
            if (neighbors.size() == 2) {
                corner = node;
                break;
            }
        }
        return corner;
    }

    std::vector<int> buildEdge(int initial) const {
        std::vector<int> edge{};
        edge.push_back(initial);
        do {
            for (const int neighbor : adjList.at(edge.back())) {
                if (edge.size() > 1 && neighbor == edge[edge.size() - 2]) continue;
                if (adjList.at(neighbor).size() > 3) continue;
                
                edge.push_back(neighbor);
                break;
            }
        } while (edge.back() != initial);

        return edge;
    }

    std::vector<int> frontierAtDepth(int start, int depth) const {
        std::vector<int> current{};
        std::unordered_set<int> visited{};
        visited.insert(start);
        current.push_back(start);
        for (int i{}; i < depth; ++i) {
            std::vector<int> frontier{};
            for (const int node : current) {
                for (const int nextNode : adjList.at(node)) {
                    auto [_, notSeen] = visited.insert(nextNode);
                    if (notSeen) frontier.push_back(nextNode);
                }
            }
            current = std::move(frontier);
        }
        return current;
    }
private:
    const AdjList& adjList;
};

struct Pos { int x; int y; };

using Grid = std::vector<std::vector<int>>;

class SolverPart2 {
public:
    SolverPart2(const AdjList& adjList,
                Pos id1, Pos id2, Pos id3) 
        : adjList(adjList)
        , id1(id1)
        , id2(id2)
        , id3(id3)
    { }

    Pos solve() const {
        const auto grid = buildGrid(findCorner());
        
        Pos pos1{};
        Pos pos2{};
        Pos pos3{};

        constexpr int target = 2026;
        Pos targetPos{};
        for (int row{}; row < (int)grid.size(); ++row) {
            for (int col{}; col < (int)grid[0].size(); ++col) {
                switch (grid[row][col]) {
                case 1: pos1 = {col, row}; break;
                case 2: pos2 = {col, row}; break;
                case 3: pos3 = {col, row}; break;
                case target: targetPos = {col, row}; break;
                }
            }
        }

        const int n = grid.size() - 1;
        // rotate 90
        if (pos2.x < pos3.x && pos3.x < pos1.x &&
            pos2.y < pos1.y && pos1.y < pos3.y) {
            std::println("Rotating 90");
            
            pos1 = {n - pos1.y, pos1.x};
            const Pos shift{id1.x - pos1.x, id1.y - pos1.y};
            return {n - targetPos.y + shift.x, targetPos.x + shift.y};
        }
        // rotate 180
        else if (pos3.x < pos1.x && pos1.x < pos2.x &&
            pos2.y < pos1.y && pos1.y < pos3.y) {
            std::println("Rotating 180");
            
            pos1 = {n - pos1.x, n - pos1.y};
            const Pos shift{id1.x - pos1.x, id1.y - pos1.y};
            return {n - targetPos.x + shift.x, n - targetPos.y + shift.y};
        }
        // rotate 270
        else if (pos1.x < pos3.x && pos3.x < pos2.x &&
            pos2.y < pos1.y && pos1.y < pos3.y) {
            std::println("Rotating 270");

            pos1 = {pos1.y, n - pos1.x};
            const Pos shift{id1.x - pos1.x, id1.y - pos1.y};
            return {targetPos.y + shift.x, n - targetPos.x + shift.y};
        }
        else {
            const bool flipX = (pos3.x < pos1.x && pos1.x < pos2.x);
            const bool flipY = (pos2.y < pos3.y && pos3.y < pos1.y);

            if (flipX) {
                std::println("Flipping X");
                pos1 = {n - pos1.x, pos1.y};
                targetPos = {n - targetPos.x, targetPos.y};
            }
            if (flipY) {
                std::println("Flipping Y");
                pos1 = {pos1.x, n - pos1.y};
                targetPos = {targetPos.x, n - targetPos.y};
            }
            const Pos shift{id1.x - pos1.x, id1.y - pos1.y};
            return {targetPos.x + shift.x, targetPos.y + shift.y};
        }
    }
private:
    Grid buildGrid(int initial) const {
        Grid grid{};
        grid.push_back({initial});
        while (true) {
            auto& row = grid.back();
            for (const int neighbor : adjList.at(row.back())) {
                if (row.size() > 1 && neighbor == row[row.size() - 2]) continue;
                
                if (grid.size() == 1) {
                    if (adjList.at(neighbor).size() > 3) continue;
                } else {
                    const int rightAbove = grid[grid.size() - 2][row.size() - 1];
                    if (neighbor == rightAbove) continue;

                    const int nextAbove = grid[grid.size() - 2][row.size()];
                    if (!adjList.at(neighbor).contains(nextAbove)) continue;
                }
                
                row.push_back(neighbor);
                break;
            }

            const auto& lastNeighbors = adjList.at(row.back());
            if (grid.size() == 1) {
                if (lastNeighbors.size() != 2) continue;
            } else if (grid.size() == grid[0].size()) {
                if (lastNeighbors.size() == 2) break;
                else continue;
            } else {
                if (lastNeighbors.size() != 3) continue;
            }

            const auto& firstNeighbors = adjList.at(row[0]);
            const auto nextStart = *std::ranges::find_if(firstNeighbors, [&](int neighbor) {
                if (grid.size() > 1 && neighbor == grid[grid.size() - 2][0])
                    return false;
                return neighbor != row[1];
            });
            grid.push_back({nextStart});
        }

        return grid;
    }

    int findCorner() const {
        for (auto&& [node, neighbors] : adjList) {
            if (neighbors.size() == 2) {
                return node;
            }
        }
        return -1;
    }
private:
    const AdjList& adjList;
    Pos id1;
    Pos id2;
    Pos id3;
};


int main(int, char* argv[]) {
    std::ifstream istr{argv[1]};
    AdjList input{};
    
    std::string line{};
    while (istr >> line) {
        const auto dash = line.find('-');
        
        const int node = std::stoi(line.substr(0, dash));
        
        auto index = dash + 1;
        while (index < line.size()) {
            const auto next = std::min(line.size(), line.find(',', index));
            
            const int neighbor = std::stoi(line.substr(index, next - index));
            input[node].insert(neighbor);
            input[neighbor].insert(node);

            index = next + 1;
        }
    }

    std::println("Part 1: {}", SolverPart1{input}.solve());

    const auto sol = SolverPart2{input, {47, 30}, {29, 59}, {56, 35}}.solve();
    std::println("Part 2: {},{}", sol.x, sol.y);
}