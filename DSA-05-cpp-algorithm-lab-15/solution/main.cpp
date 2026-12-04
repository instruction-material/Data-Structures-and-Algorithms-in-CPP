#include <cassert>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <utility>

template <typename T>
struct Node {
    T value;
    std::unique_ptr<Node> next;
};

template <typename T>
void push(std::unique_ptr<Node<T>>& head, T value) {
    head = std::make_unique<Node<T>>(Node<T>{std::move(value), std::move(head)});
}

template <typename T>
std::optional<T> pop(std::unique_ptr<Node<T>>& head) {
    if (!head) return std::nullopt;
    auto current = std::move(head);
    head = std::move(current->next);
    return std::move(current->value);
}

int main() {
    std::unique_ptr<Node<std::string>> head;
    assert(!pop(head));
    push(head, std::string{"first"});
    push(head, std::string{"second"});
    assert(pop(head) == std::optional<std::string>{"second"});
    assert(pop(head) == std::optional<std::string>{"first"});
    assert(!pop(head));
    std::unique_ptr<Node<std::unique_ptr<int>>> move_only;
    push(move_only, std::make_unique<int>(7));
    auto value = pop(move_only);
    assert(value && **value == 7 && !move_only);
    std::cout << "Linked stack pop: all checks passed\n";
}
