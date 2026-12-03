#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <string_view>
#include <unordered_set>
#include <vector>

class LinkedListSet {
  public:
    LinkedListSet() = default;
    LinkedListSet(const LinkedListSet&) = delete;
    LinkedListSet& operator=(const LinkedListSet&) = delete;

    ~LinkedListSet() {
        clear();
    }

    void add(int value) {
        if (contains(value)) {
            return;
        }
        head = new Node{value, head};
    }

    bool contains(int value) const {
        for (Node* current = head; current != nullptr;
             current = current->next) {
            if (current->value == value) {
                return true;
            }
        }
        return false;
    }

    bool remove(int value) {
        Node** link = &head;
        while (*link != nullptr && (*link)->value != value) {
            link = &(*link)->next;
        }
        if (*link == nullptr) {
            return false;
        }
        Node* removed = *link;
        *link = removed->next;
        delete removed;
        return true;
    }

    void clear() {
        while (head != nullptr) {
            Node* doomed = head;
            head = head->next;
            delete doomed;
        }
    }

  private:
    struct Node {
        int value;
        Node* next;
    };

    Node* head = nullptr;
};

class BinarySearchTreeSet {
  public:
    BinarySearchTreeSet() = default;
    BinarySearchTreeSet(const BinarySearchTreeSet&) = delete;
    BinarySearchTreeSet& operator=(const BinarySearchTreeSet&) = delete;

    ~BinarySearchTreeSet() {
        clear(root);
    }

    void add(int value) {
        add(root, value);
    }

    bool contains(int value) const {
        Node* current = root;
        while (current != nullptr) {
            if (value == current->value) {
                return true;
            }
            current = value < current->value ? current->left : current->right;
        }
        return false;
    }

    bool remove(int value) {
        return remove(root, value);
    }

  private:
    struct Node {
        int value;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    static void add(Node*& node, int value) {
        if (node == nullptr) {
            node = new Node{value};
            return;
        }
        if (value == node->value) {
            return;
        }
        if (value < node->value) {
            add(node->left, value);
        } else {
            add(node->right, value);
        }
    }

    static bool remove(Node*& node, int value) {
        if (node == nullptr) {
            return false;
        }
        if (value < node->value) {
            return remove(node->left, value);
        }
        if (value > node->value) {
            return remove(node->right, value);
        }

        if (node->left != nullptr && node->right != nullptr) {
            Node* predecessor = node->left;
            while (predecessor->right != nullptr) {
                predecessor = predecessor->right;
            }
            node->value = predecessor->value;
            return remove(node->left, node->value);
        }

        Node* removed = node;
        node = node->left != nullptr ? node->left : node->right;
        delete removed;
        return true;
    }

    static void clear(Node* node) {
        if (node == nullptr) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }

    Node* root = nullptr;
};

class AvlSet {
  public:
    AvlSet() = default;
    AvlSet(const AvlSet&) = delete;
    AvlSet& operator=(const AvlSet&) = delete;

    ~AvlSet() {
        clear(root);
    }

    void add(int value) {
        root = insert(root, value);
    }

    bool contains(int value) const {
        Node* current = root;
        while (current != nullptr) {
            if (value == current->value) {
                return true;
            }
            current = value < current->value ? current->left : current->right;
        }
        return false;
    }

    bool remove(int value) {
        bool removed = false;
        root = remove(root, value, removed);
        return removed;
    }

  private:
    struct Node {
        int value;
        int height = 1;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    static int height(Node* node) {
        return node == nullptr ? 0 : node->height;
    }

    static void refresh(Node* node) {
        node->height = 1 + std::max(height(node->left), height(node->right));
    }

    static int balance(Node* node) {
        return node == nullptr ? 0 : height(node->left) - height(node->right);
    }

    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* transfer = y->left;
        y->left = x;
        x->right = transfer;
        refresh(x);
        refresh(y);
        return y;
    }

    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* transfer = x->right;
        x->right = y;
        y->left = transfer;
        refresh(y);
        refresh(x);
        return x;
    }

    static Node* rebalance(Node* node) {
        refresh(node);
        const int nodeBalance = balance(node);
        if (nodeBalance > 1) {
            if (balance(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        if (nodeBalance < -1) {
            if (balance(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        return node;
    }

    static Node* insert(Node* node, int value) {
        if (node == nullptr) {
            return new Node{value};
        }
        if (value == node->value) {
            return node;
        }
        if (value < node->value) {
            node->left = insert(node->left, value);
        } else {
            node->right = insert(node->right, value);
        }
        return rebalance(node);
    }

    static Node* remove(Node* node, int value, bool& removed) {
        if (node == nullptr) {
            return nullptr;
        }
        if (value < node->value) {
            node->left = remove(node->left, value, removed);
        } else if (value > node->value) {
            node->right = remove(node->right, value, removed);
        } else {
            removed = true;
            if (node->left == nullptr || node->right == nullptr) {
                Node* child = node->left != nullptr ? node->left : node->right;
                delete node;
                return child;
            }

            Node* predecessor = node->left;
            while (predecessor->right != nullptr) {
                predecessor = predecessor->right;
            }
            node->value = predecessor->value;
            node->left = remove(node->left, node->value, removed);
        }
        return rebalance(node);
    }

    static void clear(Node* node) {
        if (node == nullptr) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }

    Node* root = nullptr;
};

template <typename Container> class StandardSet {
  public:
    void add(int value) { values.insert(value); }
    bool contains(int value) const { return values.contains(value); }
    bool remove(int value) { return values.erase(value) != 0; }

  private:
    Container values;
};

template <typename Collection> void checkOperations() {
    Collection values;
    std::set<int> expected;
    const std::array keys{20, 10, 30, 15, 5, 35, 15, -1, 50, 45};
    const auto checkMembership = [&] {
        for (int value = -2; value <= 51; ++value) {
            if (values.contains(value) != expected.contains(value)) {
                throw std::runtime_error("membership differs from the model");
            }
        }
    };
    checkMembership();
    for (int key : keys) {
        values.add(key);
        expected.insert(key);
        checkMembership();
    }
    for (int key : {20, 5, 50, 45, 15, 15, 99, 35, 10, -1, 30}) {
        if (values.remove(key) != (expected.erase(key) != 0)) {
            throw std::runtime_error("removal differs from the model");
        }
        checkMembership();
    }
}

template <typename Callback> long long elapsedNs(Callback callback) {
    const auto start = std::chrono::steady_clock::now();
    callback();
    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start)
        .count();
}

struct Workload {
    std::vector<int> inserts;
    std::vector<int> lookups;
    std::vector<int> removals;
};

Workload makeWorkload(std::size_t size, bool randomOrder) {
    Workload work;
    work.inserts.resize(size);
    std::iota(work.inserts.begin(), work.inserts.end(), 0);
    if (randomOrder) {
        std::mt19937 generator(42);
        std::shuffle(work.inserts.begin(), work.inserts.end(), generator);
    }
    for (int key : work.inserts) {
        work.lookups.push_back(key);
        work.lookups.push_back(-key - 1);
        work.removals.push_back(key);
        work.removals.push_back(-key - 1);
    }
    return work;
}

struct Trial {
    long long insert_ns;
    long long lookup_ns;
    long long remove_ns;
};

template <typename Collection> Trial runTrial(const Workload& work) {
    Collection values;
    const auto insert = elapsedNs([&] {
        for (int key : work.inserts) {
            values.add(key);
        }
    });
    for (int key : work.lookups) {
        if (values.contains(key) != (key >= 0)) {
            throw std::runtime_error("insert result differs from workload");
        }
    }

    std::size_t found = 0;
    const auto lookup = elapsedNs([&] {
        for (int key : work.lookups) {
            found += values.contains(key) ? 1U : 0U;
        }
    });
    std::size_t removed = 0;
    const auto remove = elapsedNs([&] {
        for (int key : work.removals) {
            removed += values.remove(key) ? 1U : 0U;
        }
    });
    if (found != work.inserts.size() || removed != found) {
        throw std::runtime_error("incorrect lookup or removal count");
    }
    for (int key : work.inserts) {
        if (values.contains(key)) {
            throw std::runtime_error("expected an empty collection");
        }
    }
    return {insert, lookup, remove};
}

template <typename Collection>
void report(std::string_view name, std::string_view order, const Workload& work) {
    const auto write = [&](std::string_view op, int sample, long long ns) {
        std::cout << order << ',' << work.inserts.size() << ',' << name << ','
                  << op << ',' << sample << ',' << ns << '\n';
    };
    (void)runTrial<Collection>(work);
    std::array<long long, 5> inserts{}, lookups{}, removals{};
    for (std::size_t i = 0; i < inserts.size(); ++i) {
        const Trial trial = runTrial<Collection>(work);
        inserts[i] = trial.insert_ns;
        lookups[i] = trial.lookup_ns;
        removals[i] = trial.remove_ns;
        const int sample = static_cast<int>(i) + 1;
        write("insert", sample, inserts[i]);
        write("lookup", sample, lookups[i]);
        write("remove", sample, removals[i]);
    }
    std::sort(inserts.begin(), inserts.end());
    std::sort(lookups.begin(), lookups.end());
    std::sort(removals.begin(), removals.end());
    write("insert", 0, inserts[2]);
    write("lookup", 0, lookups[2]);
    write("remove", 0, removals[2]);
}

int main(int argc, char** argv) {
    const bool checkOnly = argc == 2 && std::string_view(argv[1]) == "--check";
    if (argc != 1 && !checkOnly) {
        std::cerr << "Usage: benchmark [--check]\n";
        return 2;
    }

    try {
        checkOperations<StandardSet<std::set<int>>>();
        checkOperations<StandardSet<std::unordered_set<int>>>();
        checkOperations<LinkedListSet>();
        checkOperations<BinarySearchTreeSet>();
        checkOperations<AvlSet>();
        if (checkOnly) {
            std::cout << "All five set implementations passed.\n";
            return 0;
        }

        std::cout << "order,size,collection,operation,sample,nanoseconds\n";
        for (std::size_t size : {128U, 512U, 2048U}) {
            for (bool randomOrder : {false, true}) {
                const Workload work = makeWorkload(size, randomOrder);
                const std::string_view order = randomOrder ? "shuffled" : "ordered";
                report<StandardSet<std::set<int>>>("set", order, work);
                report<StandardSet<std::unordered_set<int>>>("unordered_set", order, work);
                report<LinkedListSet>("linked_list", order, work);
                report<BinarySearchTreeSet>("bst", order, work);
                report<AvlSet>("avl", order, work);
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
