#pragma once

#include "ds/AvlTree.hpp"
#include "ds/BinarySearchTree.hpp"
#include "navigation/GridGraph.hpp"

#include <string>

class NavigationModel {
public:
    static constexpr int DefaultWidth = 25;
    static constexpr int DefaultHeight = 18;
    static constexpr int MaxCells = 80 * 80;

    // Creates a map with start at cell 0 and goal at the final cell; O(1).
    NavigationModel(int width = DefaultWidth, int height = DefaultHeight);

    // Returns map dimensions; O(1).
    int width() const noexcept;
    int height() const noexcept;
    // Returns current start and goal cell IDs; O(1).
    int start() const noexcept;
    int goal() const noexcept;
    // Returns the number of grid cells; O(1).
    int cellCount() const noexcept;

    // Checks whether cell is blocked in O(log b); throws for invalid IDs.
    // b is the number of blocked cells.
    bool isBlocked(int cell) const;

    // Returns the most recently found path buffer; O(1).
    const int* path() const noexcept;
    // Returns the valid path length; O(1).
    int pathLength() const noexcept;

    // Returns the distinct route-length tree; O(1).
    const BinarySearchTree& routeLengths() const noexcept;

    // Moves the start/goal to cell, clearing any obstacle there and invalidating
    // the current path; O(log b). Throws std::out_of_range for invalid IDs.
    void setStart(int cell);
    void setGoal(int cell);

    // Adds or removes an obstacle and invalidates the current path.
    // Throws std::out_of_range for invalid IDs or std::invalid_argument if
    // blocking the start or goal; O(log b), where b is the obstacle count.
    void setBlocked(int cell, bool blocked);

    // Removes every obstacle and invalidates the current path; O(b).
    void clearObstacles() noexcept;

    // Finds a shortest path and records its step count; false if none.
    // Expected O(V + E) for search, plus average O(log r) to record its length;
    // r is the number of distinct recorded lengths.
    bool findPath();

    // Saves the map; O(V log(b + 1)) from checking each cell against the AVL tree.
    // File errors are reported as exceptions.
    void save(const std::string& filePath) const;

    // Loads a map transactionally; expected O(b log b), worst O(b^2) from
    // duplicate-check hash collisions. File and format errors throw exceptions.
    void load(const std::string& filePath);

private:
    int width_;
    int height_;
    int start_;
    int goal_;
    GridGraph graph_;
    AvlTree obstacles_;
    BinarySearchTree routeLengths_;
    int path_[MaxCells]{};
    int pathLength_ = 0;

    static bool isObstacle(int cell, const void* context);
    void validateCell(int cell) const;
};
