#include "pathfinder.hpp"
#include "raylib.h"

constexpr int CELL = 28, TOP = 90;
constexpr int W = Pathfinder::COLS * CELL, H = Pathfinder::ROWS * CELL + TOP;

static bool button(float x, const char* label) {
    Rectangle r{x, 10, 120, 34};
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRec(r, hover ? SKYBLUE : LIGHTGRAY);
    DrawText(label, int(x) + 10, 18, 18, BLACK);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int main() {
    InitWindow(W, H, "PathWeaver");
    SetTargetFPS(60);
    Pathfinder pf;
    bool running = false, started = false;
    int speed = 4;                     // search steps per frame
    enum Drag { None, Start, Target, Paint, Erase } drag = None;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (button(10, running ? "Pause" : "Run") || IsKeyPressed(KEY_SPACE)) {
            if (pf.done) pf.reset();
            running = !running;
            started = true;
        }
        if (button(140, "Step") || IsKeyPressed(KEY_S)) { running = false; started = true; pf.step(); }
        if (button(270, "Reset path") || IsKeyPressed(KEY_R)) { pf.reset(); running = started = false; }
        if (button(400, "Clear all") || IsKeyPressed(KEY_C)) { pf.clear(); running = started = false; }
        if (button(530, TextFormat("Speed: %d", speed))) speed = speed >= 16 ? 1 : speed * 2;

        Vector2 m = GetMousePosition();
        bool inGrid = m.x >= 0 && m.x < W && m.y >= TOP && m.y < H;
        int hit = inGrid ? Pathfinder::id(int(m.y - TOP) / CELL, int(m.x) / CELL) : -1;
        if (hit >= 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            drag = hit == pf.start ? Start : hit == pf.target ? Target : pf.wall[hit] ? Erase : Paint;
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) drag = None;

        // Editing restarts the search, so the picture never goes stale.
        if (hit >= 0 && drag != None) {
            bool free = hit != pf.start && hit != pf.target, changed = false;
            if (drag == Start && free && !pf.wall[hit]) { pf.start = hit; changed = true; }
            if (drag == Target && free && !pf.wall[hit]) { pf.target = hit; changed = true; }
            if (drag == Paint || drag == Erase) {
                // Sample along the mouse movement so fast drags leave no gaps.
                Vector2 d = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ? Vector2{0, 0} : GetMouseDelta();
                for (int k = 0; k <= 32; ++k) {
                    float x = m.x - d.x * k / 32, y = m.y - d.y * k / 32;
                    if (x < 0 || x >= W || y < TOP || y >= H) continue;
                    int cell = Pathfinder::id(int(y - TOP) / CELL, int(x) / CELL);
                    if (cell == pf.start || cell == pf.target || pf.wall[cell] == (drag == Paint)) continue;
                    pf.wall[cell] = drag == Paint;
                    changed = true;
                }
            }
            if (changed) { pf.reset(); running = started = false; }
        }

        if (running) {
            for (int i = 0; i < speed; ++i) pf.step();
            if (pf.done) running = false;
        }

        for (int i = 0; i < Pathfinder::N; ++i) {
            Color col = WHITE;
            if (pf.wall[i]) col = DARKGRAY;
            else if (started && pf.state[i] == State::Frontier) col = ORANGE;
            else if (pf.state[i] == State::Visited) col = SKYBLUE;
            else if (pf.state[i] == State::Path) col = YELLOW;
            if (i == pf.start) col = GREEN;
            if (i == pf.target) col = RED;
            int x = i % Pathfinder::COLS * CELL, y = i / Pathfinder::COLS * CELL + TOP;
            DrawRectangle(x, y, CELL, CELL, col);
            DrawRectangleLines(x, y, CELL, CELL, LIGHTGRAY);
        }

        const char* status = !pf.done ? TextFormat("Visited: %d", pf.visitedCount)
            : pf.length < 0 ? "No path exists"
            : TextFormat("Shortest path: %d   Visited: %d", pf.length, pf.visitedCount);
        DrawText(status, 670, 18, 18, BLACK);
        DrawText("Green: start  Red: target  Gray: wall  Orange: frontier  Blue: visited  Yellow: path   "
                 "(drag to draw / move)", 10, 60, 16, DARKGRAY);
        EndDrawing();
    }
    CloseWindow();
}
