#pragma once

#include <cstddef>

class IntHashTable {
public:
    // Integer-keyed hash table using separate chaining.
    explicit IntHashTable(std::size_t bucketCount = 16);
    ~IntHashTable();

    IntHashTable(const IntHashTable&) = delete;
    IntHashTable& operator=(const IntHashTable&) = delete;

    // Inserts key/value or replaces the value for an existing key.
    // Average/amortized O(1); worst O(n), including a possible rehash.
    void insert(int key, int value);

    // Returns whether key is present. Average O(1), worst O(n).
    bool contains(int key) const noexcept;

    // Returns the value for key; throws std::out_of_range if key is absent.
    // Average O(1), worst O(n).
    int at(int key) const;

    // Removes key if present and reports whether it was found.
    // Average O(1), worst O(n).
    bool erase(int key) noexcept;

    // Returns the number of stored keys.
    std::size_t size() const noexcept;

    // Removes all entries; takes O(n + bucketCount) time.
    void clear() noexcept;

private:
    struct Entry {
        int key;
        int value;
        Entry* next;
    };

    Entry** buckets_;
    std::size_t bucketCount_;
    std::size_t size_ = 0;

    std::size_t bucketIndex(int key) const noexcept;
    void rehash(std::size_t bucketCount);
};
