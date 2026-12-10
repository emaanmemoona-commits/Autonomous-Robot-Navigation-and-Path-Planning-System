#pragma once

#include <cstddef>
#include <stdexcept>

class Queue {
public:
    // A linked FIFO queue of integers; enqueue and dequeue take O(1) time.
    Queue() = default;
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Adds value to the back of the queue.
    void enqueue(int value);

    // Removes and returns the front value; throws std::underflow_error if empty.
    int dequeue();

    // Returns whether the queue contains no values.
    bool empty() const noexcept;

    // Returns the number of queued values.
    std::size_t size() const noexcept;

    // Removes all values; takes O(n) time.
    void clear() noexcept;

private:
    struct Node {
        explicit Node(int item) : value(item) {}
        int value;
        Node* next = nullptr;
    };

    Node* front_ = nullptr;
    Node* back_ = nullptr;
    std::size_t size_ = 0;
};
