# Autonomous Robot Navigation and Path Planning

A C++17 grid-navigation project that demonstrates five independently tested data
structures and connects them to an interactive SFML application. Edit obstacles,
choose start and goal cells, find a shortest route, and save the map for the next run.

## Data structures

| Structure | Type | Use |
| --- | --- | --- |
| `GridGraph` | Non-linear | Derives four-direction neighbors from grid coordinates and performs breadth-first shortest-path search. |
| `AvlTree` | Non-linear | Indexes blocked grid cells for balanced obstacle lookups. |
| `BinarySearchTree` | Non-linear | Stores distinct route lengths; the sidebar shows their count and minimum/maximum. |
| `IntHashTable` | Non-linear | Uses a manually allocated bucket array with linked chains to track visited nodes and predecessors. |
| `Queue` | Linear | Drives the graph's breadth-first traversal. |

Each structure has its own public header, implementation, and standalone test.
The tests do not depend on SFML.

The structures and algorithms use project-owned nodes and arrays rather than
STL containers or algorithms. `std::string` and file streams are used for text
and map persistence.

## API complexity

The public headers document API contracts and edge cases. Bounds below are
typical; `n` is the number of stored values, while `V` and `E` are the number of
vertices and edges explored by breadth-first search.

| API / operation | Time complexity | Notes |
| --- | --- | --- |
| `Queue` enqueue, dequeue, empty, size | O(1) | `clear` takes O(n). |
| `IntHashTable` insert, lookup, erase | Average/amortized O(1), worst O(n) | Insert may take O(n) when rehashing. |
| `AvlTree` insert, erase, lookup | O(log n) | The tree remains height-balanced. |
| `BinarySearchTree` insert, lookup, minimum, maximum | Average O(log n), worst O(n) | An unbalanced tree can degenerate to a chain. |
| `BinarySearchTree` in-order traversal | O(n) | Visits every stored value. |
| `GridGraph` breadth-first path search | Expected O(V + E) | Uses the hash table for visited/predecessor lookups; assumes its average O(1) operations. |

## Build and run

Install a C++17 compiler, CMake 3.16+, and SFML 3.1 or newer. For MSYS2 UCRT64:

```powershell
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-sfml
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --target robot_navigation
.\build\robot_navigation.exe
```

To build and run the test suite as well:

```powershell
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the application from the repository root so it reads and writes
`data/map.txt`; the repository includes a default 25-by-18 map with 33 obstacles
at that path. The GUI searches common Windows, Linux, and macOS system-font
locations for a sans-serif font. An emoji font is optional; the application
falls back to the sans-serif font if one is unavailable. If SFML is not
installed, CMake still builds the standalone structure tests and reports that
the GUI target was skipped.

## Controls

- **Left-click:** add or remove a wall.
- **Right-click:** move the start cell.
- **Shift + right-click:** move the goal cell.
- **Space:** find and display a shortest route.
- **S / L:** save / load `data/map.txt`.
- **C:** clear walls; **Escape:** close.

Maps use a versioned text format. Invalid dimensions, cell IDs, duplicate walls,
and malformed files are rejected with an error message; loading a rejected map
does not replace the current map. Grid dimensions are limited to 80 by 80.

## Input and output

The GUI is the primary input interface. The persistent file begins with
`AUTONAV 1`, followed by width, height, start ID, goal ID, obstacle count, and
one linear cell ID per obstacle. A found route is highlighted in blue; the
window title reports its step count. The sidebar lists the controls and shows
the number, shortest, and longest of the distinct route lengths found since
the last map load. A robot marks the start, boxes mark obstacles, and a person
marks the goal.

## Future improvements

- Add weighted terrain and A* route planning.
- Show full route history and map dimensions as in-window text.
- Support configurable map sizes and additional persistence formats.

## Contributors

- Memoona Emaan - 2501007
- Fatima Wasim - 2501079
- Aimen Yousaf - 2501111