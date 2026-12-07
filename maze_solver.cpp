#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>
using namespace std;
struct Result {
    bool found = false;
    int length = 0;
    int expanded = 0;
    double milliseconds = 0.0;
    vector<int> path;
};
struct MazeGraph {
    vector<string> grid;
    vector<vector<int>> adj;
    int rows = 0, cols = 0, start = -1, goal = -1, edges = 0;
};
const vector<string> DEMO_MAZE = {
    "####################",
    "#S     #       #   #",
    "#####  # ##### # # #",
    "#      #     #   # #",
    "# ######### ##### #",
    "#         #       #",
    "####### # ####### #",
    "#       #       #E#",
    "####################"
};
bool loadMaze(istream& input, MazeGraph& maze) {
    string line;
    while (getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        if (line.size() > 200 || maze.grid.size() >= 200) {
            cerr << "Maze dimensions must not exceed 200 x 200.\n";
            return false;
        }
        if (!maze.grid.empty() && line.size() != maze.grid.front().size()) {
            cerr << "All maze rows must have the same length.\n";
            return false;
        }
        maze.grid.push_back(line);
    }
    if (maze.grid.empty()) { cerr << "Maze is empty.\n"; return false; }
    maze.rows = static_cast<int>(maze.grid.size());
    maze.cols = static_cast<int>(maze.grid.front().size());
    int starts = 0, goals = 0;
    for (int r = 0; r < maze.rows; ++r) {
        for (int c = 0; c < maze.cols; ++c) {
            if (maze.grid[r][c] == 'S') { maze.start = r * maze.cols + c; ++starts; }
            if (maze.grid[r][c] == 'E') { maze.goal = r * maze.cols + c; ++goals; }
            if (maze.grid[r][c] != '#' && maze.grid[r][c] != 'S' &&
                maze.grid[r][c] != 'E' && maze.grid[r][c] != ' ') {
                cerr << "Maze cells must be '#', space, 'S' or 'E'.\n";
                return false;
            }
        }
    }
    if (starts != 1 || goals != 1) {
        cerr << "Maze must contain exactly one S and one E.\n";
        return false;
    }
    return true;
}
bool isOpen(const MazeGraph& maze, int r, int c) {
    return r >= 0 && r < maze.rows && c >= 0 && c < maze.cols &&
           maze.grid[r][c] != '#';
}
void buildGraph(MazeGraph& maze) {
    maze.adj.assign(maze.rows * maze.cols, {});
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};
    for (int r = 0; r < maze.rows; ++r) {
        for (int c = 0; c < maze.cols; ++c) {
            if (!isOpen(maze, r, c)) continue;
            int u = r * maze.cols + c;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (isOpen(maze, nr, nc)) {
                    maze.adj[u].push_back(nr * maze.cols + nc);
                    if (d == 1 || d == 3) ++maze.edges;
                }
            }
        }
    }
}
vector<int> makePath(int start, int goal, const vector<int>& parent) {
    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == start) break;
    }
    if (path.empty() || path.back() != start) return {};
    reverse(path.begin(), path.end());
    return path;
}
Result breadthFirstSearch(const MazeGraph& maze) {
    auto begin = chrono::steady_clock::now();
    Result result;
    vector<int> parent(maze.adj.size(), -1);
    vector<char> seen(maze.adj.size(), false);
    queue<int> frontier;
    seen[maze.start] = true;
    frontier.push(maze.start);
    while (!frontier.empty()) {
        int u = frontier.front(); frontier.pop();
        ++result.expanded;
        if (u == maze.goal) { result.found = true; break; }
        for (int v : maze.adj[u]) if (!seen[v]) {
            seen[v] = true; parent[v] = u; frontier.push(v);
        }
    }
    if (result.found) { result.path = makePath(maze.start, maze.goal, parent); result.length = static_cast<int>(result.path.size()) - 1; }
    result.milliseconds = chrono::duration<double, milli>(chrono::steady_clock::now() - begin).count();
    return result;
}
Result depthFirstSearch(const MazeGraph& maze) {
    auto begin = chrono::steady_clock::now();
    Result result;
    vector<int> parent(maze.adj.size(), -1);
    vector<char> seen(maze.adj.size(), false);
    stack<int> frontier;
    seen[maze.start] = true; frontier.push(maze.start);
    while (!frontier.empty()) {
        int u = frontier.top(); frontier.pop();
        ++result.expanded;
        if (u == maze.goal) { result.found = true; break; }
        for (auto it = maze.adj[u].rbegin(); it != maze.adj[u].rend(); ++it) {
            int v = *it;
            if (!seen[v]) { seen[v] = true; parent[v] = u; frontier.push(v); }
        }
    }
    if (result.found) { result.path = makePath(maze.start, maze.goal, parent); result.length = static_cast<int>(result.path.size()) - 1; }
    result.milliseconds = chrono::duration<double, milli>(chrono::steady_clock::now() - begin).count();
    return result;
}
int manhattan(const MazeGraph& maze, int a, int b) {
    return abs(a / maze.cols - b / maze.cols) + abs(a % maze.cols - b % maze.cols);
}
Result bestFirstSearch(const MazeGraph& maze, bool useHeuristic) {
    auto begin = chrono::steady_clock::now();
    Result result;
    const int n = static_cast<int>(maze.adj.size());
    const int infinity = n + 1;
    vector<int> distance(n, infinity), parent(n, -1);
    vector<char> closed(n, false);
    using Entry = pair<int, int>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> frontier;
    distance[maze.start] = 0;
    frontier.push({useHeuristic ? manhattan(maze, maze.start, maze.goal) : 0, maze.start});
    while (!frontier.empty()) {
        auto [priority, u] = frontier.top(); frontier.pop();
        (void)priority;
        if (closed[u]) continue;
        closed[u] = true; ++result.expanded;
        if (u == maze.goal) { result.found = true; break; }
        for (int v : maze.adj[u]) {
            int candidate = distance[u] + 1;
            if (candidate < distance[v]) {
                distance[v] = candidate; parent[v] = u;
                int h = useHeuristic ? manhattan(maze, v, maze.goal) : 0;
                frontier.push({candidate + h, v});
            }
        }
    }
    if (result.found) { result.path = makePath(maze.start, maze.goal, parent); result.length = static_cast<int>(result.path.size()) - 1; }
    result.milliseconds = chrono::duration<double, milli>(chrono::steady_clock::now() - begin).count();
    return result;
}
void printSolution(const MazeGraph& maze, const Result& result) {
    vector<string> output = maze.grid;
    for (size_t i = 1; i + 1 < result.path.size(); ++i) {
        int v = result.path[i]; output[v / maze.cols][v % maze.cols] = '*';
    }
    for (const string& row : output) cout << row << '\n';
}
int main(int argc, char* argv[]) {
    MazeGraph maze;
    if (argc > 2) { cerr << "Usage: maze_solver [maze_file]\n"; return EXIT_FAILURE; }
    if (argc == 2) {
        ifstream file(argv[1]);
        if (!file) { cerr << "Cannot open maze file: " << argv[1] << '\n'; return EXIT_FAILURE; }
        if (!loadMaze(file, maze)) return EXIT_FAILURE;
    } else {
        istringstream demo;
        for (const string& row : DEMO_MAZE) demo << row << '\n';
        if (!loadMaze(demo, maze)) return EXIT_FAILURE;
    }
    buildGraph(maze);
    cout << "Maze size: " << maze.rows << " x " << maze.cols << '\n';
    cout << "Graph edges: " << maze.edges << "\n\n";
    const vector<string> names = {"BFS", "DFS", "Dijkstra", "A*"};
    vector<Result> results = {breadthFirstSearch(maze), depthFirstSearch(maze),
                              bestFirstSearch(maze, false), bestFirstSearch(maze, true)};
    for (size_t i = 0; i < results.size(); ++i) {
        cout << "=== " << names[i] << " ===\n";
        if (results[i].found) printSolution(maze, results[i]);
        else cout << "No path exists from S to E.\n";
        cout << '\n';
    }
    cout << "Algorithm   Found   Path length   Expanded   Time (ms)\n";
    for (size_t i = 0; i < results.size(); ++i) {
        const Result& r = results[i];
        cout << names[i] << "          " << (r.found ? "Yes" : "No") << "      ";
        if (r.found) cout << r.length; else cout << '-';
        cout << "            " << r.expanded << "          " << r.milliseconds << '\n';
    }
    return EXIT_SUCCESS;
}
