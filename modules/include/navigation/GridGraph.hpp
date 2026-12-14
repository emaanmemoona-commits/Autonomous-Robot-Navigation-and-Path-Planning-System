#pragma once

class GridGraph {
public:
    // Creates a four-direction grid; each dimension must be between 1 and 80.
    GridGraph(int width, int height);

    // Returns the grid width.
    int width() const noexcept;

    // Returns the grid height.
    int height() const noexcept;

    // Returns width() * height().
    int nodeCount() const noexcept;

    // Returns whether node is a valid linear cell ID.
    bool containsNode(int node) const noexcept;

    // Finds a shortest path using breadth-first search. On success, outputPath
    // receives start through goal (inclusive); on failure outputLength is zero.
    // The buffer must hold at least nodeCount() entries. Expected O(V + E)
    // when the internal hash table has average O(1) operations.
    bool findPath(int start, int goal,
                  bool (*isBlocked)(int, const void*), const void* context,
                  int* outputPath, int pathCapacity, int& outputLength) const;

private:
    int width_;
    int height_;
};
