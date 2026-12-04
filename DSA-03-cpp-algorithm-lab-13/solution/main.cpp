#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

bool has_subset(const std::vector<int>& values, long long target, std::size_t index = 0) {
    if (target == 0) return true;
    if (index == values.size()) return false;
    return has_subset(values, target - values[index], index + 1) ||
           has_subset(values, target, index + 1);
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
