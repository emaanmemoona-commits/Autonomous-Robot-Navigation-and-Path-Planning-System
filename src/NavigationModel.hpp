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

    // Creates a map with start at cell 0 and goal at the final cell.
    NavigationModel(int width = DefaultWidth, int height = DefaultHeight);

    // Map dimensions and cell count.
    int width() const noexcept;
    int height() const noexcept;
    // Current start and goal cell IDs.
    int start() const noexcept;
    int goal() const noexcept;
    int cellCount() const noexcept;

    // Checks whether cell is blocked; throws std::out_of_range for invalid IDs.
    bool isBlocked(int cell) const;

    // Returns the most recently found path buffer and its valid length.
    const int* path() const noexcept;
    int pathLength() const noexcept;

    // Returns the distinct route lengths found since construction or last load.
    const BinarySearchTree& routeLengths() const noexcept;

    // Moves the start/goal to cell, clearing any obstacle there and invalidating
    // the current path. Throws std::out_of_range for invalid IDs.
    void setStart(int cell);
    void setGoal(int cell);

    // Adds or removes an obstacle and invalidates the current path.
    // Throws std::out_of_range for invalid IDs or std::invalid_argument if
    // blocking the start or goal.
    void setBlocked(int cell, bool blocked);

    // Removes every obstacle and invalidates the current path.
    void clearObstacles() noexcept;

    // Finds a shortest path and records its step count; returns false if none.
    bool findPath();

    // Saves or loads a map. File and format errors are reported as exceptions.
    void save(const std::string& filePath) const;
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
