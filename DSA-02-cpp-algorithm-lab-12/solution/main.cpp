#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <vector>

using Graph = std::vector<std::vector<std::size_t>>;

std::vector<std::size_t> shortest_route(const Graph& graph, std::size_t start, std::size_t goal) {
    const auto missing = graph.size();
    if (start >= missing || goal >= missing) return {};
    std::vector<std::size_t> previous(graph.size(), missing);
    std::queue<std::size_t> pending;
    previous[start] = start;
    pending.push(start);
    while (!pending.empty()) {
        const auto current = pending.front();
        pending.pop();
        if (current == goal) break;
        for (const auto next : graph[current]) {
            if (previous[next] != missing) continue;
            previous[next] = current;
            pending.push(next);
        }
    }
    if (previous[goal] == missing) return {};
    std::vector<std::size_t> route;
    for (auto node = goal; node != start; node = previous[node]) {
        route.push_back(node);
    }
    route.push_back(start);
    std::reverse(route.begin(), route.end());
    return route;
}

int main() {
    const Graph graph{{1, 2}, {0, 3}, {0, 3}, {1, 2}, {}};
    assert((shortest_route(graph, 0, 3) == std::vector<std::size_t>{0, 1, 3}));
    assert((shortest_route(graph, 3, 0) == std::vector<std::size_t>{3, 1, 0}));
    assert((shortest_route(graph, 2, 2) == std::vector<std::size_t>{2}));
    assert(shortest_route(graph, 0, 4).empty());
    assert(shortest_route(graph, 0, 5).empty());
    std::cout << "Minimum-hop graph route: all checks passed\n";
}
