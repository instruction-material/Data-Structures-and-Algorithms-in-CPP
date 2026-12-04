#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <vector>

using Graph = std::vector<std::vector<std::size_t>>;

std::vector<std::size_t> shortest_route(const Graph& graph, std::size_t start, std::size_t goal) {
    // TODO: Implement the contract in README.md.
    (void)graph;
    (void)start;
    (void)goal;
    return {};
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
