#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using Bounds = std::array<std::size_t, 2>;

Bounds partition_values(std::vector<int>& values, int pivot) {
    std::size_t lower = 0;
    std::size_t current = 0;
    std::size_t upper = values.size();
    while (current < upper) {
        if (values[current] < pivot) {
            std::swap(values[lower++], values[current++]);
        } else if (values[current] > pivot) {
            std::swap(values[current], values[--upper]);
        } else {
            ++current;
        }
    }
    return {lower, upper};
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
