#include "../src/pathfinder.hpp"
#include <cstdio>
#include <cstdlib>

// Compares Dijkstra against plain BFS on random grids.
int main() {
    std::srand(1);
    for (int t = 0; t < 2000; ++t) {
        Pathfinder p;
        for (int i = 0; i < p.N; ++i) p.wall[i] = std::rand() % 10 < 3;
        p.start = std::rand() % p.N;
        p.target = std::rand() % p.N;
        p.wall[p.start] = p.wall[p.target] = false;
        p.reset();
        p.solve();
        std::vector<int> d(p.N, -1), q{p.start};
        d[p.start] = 0;
        for (size_t i = 0; i < q.size(); ++i) {
            int u = q[i];
            for (int v : {u - p.COLS, u + p.COLS, u % p.COLS ? u - 1 : -1,
                          u % p.COLS < p.COLS - 1 ? u + 1 : -1})
                if (v >= 0 && v < p.N && !p.wall[v] && d[v] < 0) { d[v] = d[u] + 1; q.push_back(v); }
        }
        if (p.length != d[p.target]) { std::puts("FAIL"); return 1; }
    }
    std::puts("PASS: 2000 random grids");
}
