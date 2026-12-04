#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

using Run = std::array<std::size_t, 2>; // start index and length

Run longest_run(const std::vector<int>& values) {
    if (values.empty()) return {0, 0};
    Run best{0, 1};
    std::size_t start = 0;
    for (std::size_t index = 1; index < values.size(); ++index) {
        if (values[index] <= values[index - 1]) start = index;
        const auto length = index - start + 1;
        if (length > best[1]) best = {start, length};
    }
    return best;
}

int main() {
    assert((longest_run({4, 2, 3, 3, 5, 6}) == Run{3, 3}));
    assert((longest_run({1, 2, 0, 1}) == Run{0, 2}));
    assert((longest_run({}) == Run{0, 0}));
    assert((longest_run({7}) == Run{0, 1}));
    assert((longest_run({7, 7, 7}) == Run{0, 1}));
    std::cout << "Longest increasing run: all checks passed\n";
}
