#include <cassert>
#include <iostream>
#include <limits>
#include <optional>

struct Node {
    int value;
    const Node* left = nullptr;
    const Node* right = nullptr;
};

bool valid_tree(const Node* node, std::optional<int> lower = {},
                std::optional<int> upper = {}) {
    if (!node) return true;
    if ((lower && node->value <= *lower) || (upper && node->value >= *upper)) {
        return false;
    }
    return valid_tree(node->left, lower, node->value) &&
           valid_tree(node->right, node->value, upper);
}

int main() {
    const Node minimum{std::numeric_limits<int>::min()};
    const Node maximum{std::numeric_limits<int>::max()};
    const Node valid{10, &minimum, &maximum};
    assert(valid_tree(&valid));
    const Node misplaced{12};
    const Node left{5, nullptr, &misplaced};
    const Node invalid{10, &left, nullptr};
    assert(!valid_tree(&invalid));
    const Node duplicate{10};
    const Node duplicate_tree{10, &duplicate, nullptr};
    assert(!valid_tree(&duplicate_tree));
    assert(valid_tree(nullptr));
    std::cout << "Whole-tree BST validation: all checks passed\n";
}
