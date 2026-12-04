#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

bool has_subset(const std::vector<int>& values, long long target, std::size_t index = 0) {
    // TODO: Implement the contract in README.md.
    (void)values;
    (void)target;
    (void)index;
    return false;
}

int main() {
    assert(has_subset({5, -2, 8}, 3));
    assert(has_subset({5, -2, 8}, -2));
    assert(has_subset({7, 7}, 14));
    assert(!has_subset({7}, 14));
    assert(!has_subset({5, -2, 8}, 4));
    assert(has_subset({}, 0));
    std::cout << "Signed subset search: all checks passed\n";
}
