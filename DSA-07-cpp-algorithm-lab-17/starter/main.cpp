#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

using Counts = std::array<std::size_t, 2>;

Counts count_probes(const std::vector<int>& sorted, const std::vector<int>& queries) {
    // TODO: Implement the contract in README.md.
    (void)sorted;
    (void)queries;
    return {0, 0};
}

int main() {
    const std::vector<int> sorted{1, 3, 5, 7, 9, 11, 13};
    assert((count_probes(sorted, {1, 7, 13, 2}) == Counts{19, 10}));
    assert((count_probes(sorted, {1}) == Counts{1, 3}));
    assert((count_probes({5}, {5, 7}) == Counts{2, 2}));
    assert((count_probes({}, {42}) == Counts{0, 0}));
    assert((count_probes(sorted, {}) == Counts{0, 0}));
    std::cout << "Deterministic search workload: all checks passed\n";
}
