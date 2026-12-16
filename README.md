# PathWeaver
Interactive shortest-path visualizer in C++17 (raylib), using priority-queue Dijkstra on a 2D grid.

## Build and run
Needs CMake, Git and a C++ compiler. The first build downloads raylib.

    cmake -B build
    cmake --build build
    ./build/pathweaver          # Windows: look for pathweaver.exe inside build
    ./build/pathweaver_test

## Controls
Drag to draw or erase walls, drag the green/red cells to move start/target.
Space: run/pause, S: step, R: reset path, C: clear all.
