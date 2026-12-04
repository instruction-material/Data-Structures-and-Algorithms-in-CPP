#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using Bounds = std::array<std::size_t, 2>;

Bounds partition_values(std::vector<int>& values, int pivot) {
    // TODO: Implement the contract in README.md.
    (void)values;
    (void)pivot;
    return {0, 0};
}

int main() {
    std::vector<int> values{3, 1, 3, 4, 0, 3};
    auto original = values;
    assert((partition_values(values, 3) == Bounds{2, 5}));
    assert(values[0] < 3 && values[1] < 3);
    assert(values[2] == 3 && values[3] == 3 && values[4] == 3);
    assert(values[5] > 3);
    std::sort(original.begin(), original.end());
    std::sort(values.begin(), values.end());
    assert(original == values);
    values = {3, 3, 3};
    assert((partition_values(values, 3) == Bounds{0, 3}));
    values.clear();
    assert((partition_values(values, 3) == Bounds{0, 0}));
    std::cout << "Three-way partition: all checks passed\n";
}
