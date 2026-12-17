#pragma once

#include <cstddef>

class AvlTree {
public:
    // Self-balancing AVL tree storing distinct integers.
    AvlTree() = default;
    ~AvlTree();

    AvlTree(const AvlTree&) = delete;
    AvlTree& operator=(const AvlTree&) = delete;

    // Inserts value unless it is already present. O(log n).
    bool insert(int value);

    // Removes value if present. O(log n).
    bool erase(int value);

    // Returns whether value is present. O(log n).
    bool contains(int value) const noexcept;

    // Returns the tree height (zero when empty); O(1).
    int height() const noexcept;

    // Returns the number of stored values.
    std::size_t size() const noexcept;

    // Removes all values; takes O(n) time.
    void clear() noexcept;

private:
    struct Node {
        explicit Node(int item) : value(item) {}
        int value;
        int height = 1;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    Node* root_ = nullptr;
    std::size_t size_ = 0;

    static int height(const Node* node) noexcept;
    static int balanceFactor(const Node* node) noexcept;
    static void updateHeight(Node* node) noexcept;
    static Node* rotateLeft(Node* node) noexcept;
    static Node* rotateRight(Node* node) noexcept;
    static Node* rebalance(Node* node) noexcept;
    static Node* insert(Node* node, int value, bool& inserted);
    static Node* erase(Node* node, int value, bool& erased);
    static Node* detachMinimum(Node* node, Node*& minimum);
    static void destroy(Node* node) noexcept;
};
