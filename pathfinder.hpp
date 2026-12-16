#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

enum class State { Unvisited, Frontier, Visited, Path };

// Dijkstra on a 4-connected grid, advanced one node at a time so it can be drawn.
class Pathfinder {
public:
    static constexpr int ROWS = 20, COLS = 36, N = ROWS * COLS;
    std::vector<bool> wall = std::vector<bool>(N, false);
    std::vector<State> state;
    int start = id(10, 5), target = id(10, 30);
    int visitedCount = 0, length = -1;
    bool done = false;

    static int id(int r, int c) { return r * COLS + c; }
    Pathfinder() { reset(); }

    void reset() {
        state.assign(N, State::Unvisited);
        dist.assign(N, N + 1);
        prev.assign(N, -1);
        pq = {};
        dist[start] = 0;
        pq.push({0, start});
        state[start] = State::Frontier;
        visitedCount = 0;
        length = -1;
        done = false;
    }
    void clear() { wall.assign(N, false); reset(); }

    void step() {
        if (done) return;
        while (!pq.empty() && state[pq.top().second] == State::Visited) pq.pop();
        if (pq.empty()) { done = true; return; }   // target unreachable
        int u = pq.top().second;
        pq.pop();
        state[u] = State::Visited;
        ++visitedCount;
        if (u == target) { backtrack(); return; }

        const int r = u / COLS, c = u % COLS;
        const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) continue;
            int v = id(nr, nc);
            if (wall[v] || dist[u] + 1 >= dist[v]) continue;
            dist[v] = dist[u] + 1;
            prev[v] = u;
            state[v] = State::Frontier;
            pq.push({dist[v], v});
        }
    }
    void solve() { while (!done) step(); }

private:
    using Item = std::pair<int, int>;   // {distance, cell}
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    std::vector<int> dist, prev;

    void backtrack() {
        length = dist[target];
        for (int v = target; v != -1; v = prev[v]) state[v] = State::Path;
        done = true;
    }
};
