# Maze Solver Using Graphs

A C++17 maze solver that models open cells as vertices in an adjacency-list graph and compares Breadth-First Search (BFS), Depth-First Search (DFS), Dijkstra's algorithm, and A* search.

## Features

- Reads a maze from a text file or uses a built-in demo.
- Finds and displays paths for four graph-search algorithms.
- Reports path length, expanded nodes, and elapsed time.
- Validates maze dimensions, row lengths, and start/end markers.

## Maze format

Use `#` for a wall, a space for an open cell, `S` for the start, and `E` for the destination. Every row must have the same width and the maze must contain exactly one `S` and one `E`. The maximum supported size is 200 by 200 cells.

## Build

Requires a C++17 compiler such as GCC.

```sh
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -o maze_solver maze_solver.cpp
```

## Run

```sh
./maze_solver                 # built-in demo maze
./maze_solver my_maze.txt     # solve a maze from a file
```

On Windows, run the generated program as `maze_solver.exe`.

## Project report

`Maze_Solver_Graph_Report_Cpp.docx` contains the project write-up and complete C++ source listing.
