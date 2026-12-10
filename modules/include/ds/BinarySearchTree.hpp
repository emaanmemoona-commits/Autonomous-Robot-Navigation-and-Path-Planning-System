#pragma once

#include <cstddef>

class BinarySearchTree {
public:
    // Unbalanced binary search tree storing distinct integers.
    BinarySearchTree() = default;
    ~BinarySearchTree();

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    // Inserts value unless it is already present. Average O(log n), worst O(n).
    bool insert(int value);

    // Returns whether value is present. Average O(log n), worst O(n).
    bool contains(int value) const noexcept;

    // Returns the smallest value; throws std::underflow_error if empty.
    // Average O(log n), worst O(n).
    int minimum() const;

    // Returns the largest value; throws std::underflow_error if empty.
    // Average O(log n), worst O(n).
    int maximum() const;

    // Writes values in ascending order and returns the number written.
    // Throws std::invalid_argument if output is null or too small; O(n).
    std::size_t inOrder(int* output, std::size_t capacity) const;

    // Returns the number of stored values.
    std::size_t size() const noexcept;

    // Removes all values; takes O(n) time.
    void clear() noexcept;

private:
    struct Node {
        explicit Node(int item) : value(item) {}
        int value;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    Node* root_ = nullptr;
    std::size_t size_ = 0;

    static void destroy(Node* node) noexcept;
    static bool insert(Node*& node, int value);
    static bool contains(const Node* node, int value) noexcept;
    static void collectInOrder(const Node* node, int* output, std::size_t& index);
};
