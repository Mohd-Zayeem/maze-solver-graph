<table>
<tr>
<td width="150" align="center"><img src="maze-icon.svg" width="120" alt="Maze with a highlighted solution path"></td>
<td>
<h1>Maze Solver Using Graphs</h1>
<p>A C++17 maze solver that models open cells as a graph and compares BFS, DFS, Dijkstra’s algorithm, and A* search.</p>
<img src="project-badges.svg" width="444" alt="C++17, Graph Search, MIT License">
</td>
</tr>
</table>

This Data Structures project turns a rectangular text maze into an undirected graph. Each open cell is a vertex, and edges connect horizontally or vertically adjacent cells. The solver searches the same graph with four algorithms and prints each route along with path length, expanded nodes, and elapsed time.

## Algorithms

| Algorithm | Search structure | What it shows |
| --- | --- | --- |
| Breadth-First Search (BFS) | FIFO queue | Finds a shortest path when every move has equal cost. |
| Depth-First Search (DFS) | LIFO stack | Finds a route, but the route may be longer than the shortest path. |
| Dijkstra | Min-priority queue | Finds shortest paths for non-negative costs; with unit costs it agrees with BFS. |
| A* | Min-priority queue and Manhattan heuristic | Uses distance to the goal to guide search while preserving shortest-path results on this grid. |

## Results reported in the project report

The report compares a perfect maze (T1), a random-obstacle grid (T2), a larger maze with loops (T3), and an unreachable goal (T4). The figures below are the report’s recorded results.

| Case | Shortest path | DFS path | BFS expanded | A* expanded |
| --- | ---: | ---: | ---: | ---: |
| T1, perfect maze | 36 | 36 | 44 | 39 |
| T2, random obstacles | 65 | 121 | 372 | 213 |
| T3, larger maze with loops | 236 | 632 | 1,568 | 1,248 |

BFS, Dijkstra, and A* returned the same shortest-path length in all three solvable cases. A* expanded fewer nodes than BFS in each case. In T4, the graph had 28 open vertices, of which 10 were reachable from the start; each algorithm reported that no path existed.

## Project visuals

Nine figures from the project report are included here: the maze-to-graph model, solver workflow, 5 × 5 sample input and solution, larger maze run, and algorithm comparison charts.

<table>
<tr><td align="center"><b>Institution logo shown in the report</b><br><img src="images/institution-logo.jpg" width="300" alt="Institution logo from the project report"></td><td align="center"><b>Maze and equivalent graph</b><br><img src="images/maze-and-graph.png" width="500" alt="Maze grid and its equivalent graph representation"></td></tr>
<tr><td align="center"><b>Solver workflow</b><br><img src="images/solver-flowchart.png" width="500" alt="Flowchart showing maze parsing, graph construction, search algorithms, and path output"></td><td align="center"><b>Algorithm comparison</b><br><img src="images/algorithm-results.png" width="500" alt="Charts comparing path lengths and expanded nodes"></td></tr>
</table>

### Sample run: 5 × 5 maze

<table>
<tr><td align="center"><b>Input</b><br><img src="images/sample-input-5x5.png" width="450" alt="Five by five sample maze input with start and goal coordinates"></td><td align="center"><b>Output</b><br><img src="images/sample-output-5x5.png" width="450" alt="Solved five by five maze with the route highlighted"></td></tr>
</table>

### Larger maze run

<table>
<tr><td align="center"><b>Input run</b><br><img src="images/large-maze-input.png" width="330" alt="Console input for the larger maze run"></td><td align="center"><b>Maze layout</b><br><img src="images/large-maze-layout.png" width="330" alt="Original larger maze layout"></td><td align="center"><b>Solved output</b><br><img src="images/large-maze-solved.png" width="330" alt="Larger maze after the solver marks its route"></td></tr>
</table>

## Build and run

Requires a C++17 compiler such as GCC.

~~~sh
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -o maze_solver maze_solver.cpp
./maze_solver                 # run the built-in demo maze
./maze_solver my_maze.txt     # solve a maze from a text file
~~~

On Windows, run the generated program as maze_solver.exe or ./maze_solver.exe.

## Maze input format

Use # for a wall, a space for an open cell, S for the start, and E for the goal. All rows must have the same width, and the maze must contain exactly one S and one E. The maximum supported size is 200 × 200 cells.

~~~text
#######
#S   E#
#######
~~~

Blank lines are ignored. Pass the maze filename as the program’s only argument; with no argument, it uses the built-in demo.

## Repository contents

- [maze_solver.cpp](maze_solver.cpp): complete C++17 implementation.
- [maze-icon.svg](maze-icon.svg) and [project-badges.svg](project-badges.svg): README title graphics.
- [images/](images/): nine figures and screenshots from the report.
- [LICENSE](LICENSE): MIT License.

The full project report is not included in the current repository file list. The README summarizes the implementation and the report’s recorded evaluation results.
