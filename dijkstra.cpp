#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <limits>
#include <algorithm>

using namespace std;

struct Cell {
    int r;
    int c;
};

struct Result {
    bool found;
    int dist;
    vector<Cell> visited;
    vector<Cell> path;
};

class Grid {
private:
    int rows;
    int cols;
    vector<vector<bool>> wall;

    bool inBounds(int r, int c) const {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }

public:
    Grid(int rows, int cols)
        : rows(rows), cols(cols), wall(rows, vector<bool>(cols, false)) {}

    void setWall(int r, int c, bool flag = true) {
        if (inBounds(r, c)) {
            wall[r][c] = flag;
        }
    }

    void clearWalls() {
        for (int r = 0; r < rows; ++r) {
            fill(wall[r].begin(), wall[r].end(), false);
        }
    }

    Result dijkstra(Cell start, Cell end) const {
        Result res;
        res.found = false;
        res.dist = -1;

        if (!inBounds(start.r, start.c) || !inBounds(end.r, end.c)) {
            return res;
        }
        if (wall[start.r][start.c] || wall[end.r][end.c]) {
            return res;
        }

        const int INF = numeric_limits<int>::max();
        vector<vector<int>> dist(rows, vector<int>(cols, INF));
        vector<vector<bool>> vis(rows, vector<bool>(cols, false));
        vector<vector<Cell>> prev(rows, vector<Cell>(cols, {-1, -1}));

        using Node = tuple<int, int, int>; // {dist, r, c}
        priority_queue<Node, vector<Node>, greater<Node>> pq;

        dist[start.r][start.c] = 0;
        pq.push({0, start.r, start.c});

        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        while (!pq.empty()) {
            auto [d, r, c] = pq.top();
            pq.pop();

            if (vis[r][c]) continue;
            vis[r][c] = true;
            res.visited.push_back({r, c});

            if (r == end.r && c == end.c) {
                res.found = true;
                break;
            }

            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k];
                int nc = c + dc[k];

                if (!inBounds(nr, nc)) continue;
                if (wall[nr][nc] || vis[nr][nc]) continue;

                int nd = d + 1;
                if (nd < dist[nr][nc]) {
                    dist[nr][nc] = nd;
                    prev[nr][nc] = {r, c};
                    pq.push({nd, nr, nc});
                }
            }
        }

        if (res.found) {
            vector<Cell> rev;
            Cell cur = end;
            while (cur.r != -1 && cur.c != -1) {
                rev.push_back(cur);
                if (cur.r == start.r && cur.c == start.c) break;
                cur = prev[cur.r][cur.c];
            }
            reverse(rev.begin(), rev.end());

            if (!rev.empty() && rev.front().r == start.r && rev.front().c == start.c) {
                res.path = rev;
                res.dist = static_cast<int>(rev.size()) - 1;
            } else {
                res.found = false;
                res.dist = -1;
            }
        }

        return res;
    }
};

int main() {
    int rows = 0, cols = 0;
    if (!(cin >> rows >> cols) || rows <= 0 || cols <= 0) {
        cerr << "Invalid grid dimensions\n";
        return 1;
    }

    Cell start, end;
    int walls = 0;
    if (!(cin >> start.r >> start.c >> end.r >> end.c >> walls) || walls < 0) {
        cerr << "Invalid start, end, or wall count\n";
        return 1;
    }

    Grid g(rows, cols);
    for (int i = 0; i < walls; ++i) {
        int r = 0, c = 0;
        if (!(cin >> r >> c)) {
            cerr << "Invalid wall coordinates\n";
            return 1;
        }
        g.setWall(r, c, true);
    }

    Result res = g.dijkstra(start, end);

    cout << "REACHABLE " << (res.found ? 1 : 0) << "\n";
    cout << "DISTANCE " << res.dist << "\n";
    cout << "VISITED_COUNT " << res.visited.size() << "\n";

    cout << "VISITED";
    for (const auto& cell : res.visited) {
        cout << " " << cell.r << " " << cell.c;
    }
    cout << "\n";

    cout << "PATH";
    for (const auto& cell : res.path) {
        cout << " " << cell.r << " " << cell.c;
    }
    cout << "\n";

    return 0;
}
