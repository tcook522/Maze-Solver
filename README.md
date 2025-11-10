# Maze Solver (Serial)

Overview
--------
This program reads a maze from a text file, finds a shortest path from `S` (start) to `E` (end) using Breadth-First Search (BFS), and writes the solved maze to `maze.out`. The solver is a single-threaded (serial) C program that marks the solution path with directional symbols and marks explored-but-wrong cells with `.`.

Features
--------
- Finds shortest path (BFS).
- Marks path from `S` to `E` using: `^` (up), `>` (right), `v` (down), `<` (left).
- Preserves `S` and `E` characters.
- Marks explored but incorrect cells with `.`.
- Writes output to `maze.out`.

Requirements
------------
- C compiler (gcc or clang).
- Standard C library headers: `<stdio.h>`, `<stdlib.h>`, `<stdbool.h>`.

Build
-----
A makefile is included, simply run:
```bash
make
```

Usage
-----
Run the program with a single argument: the path to the maze input file.

```bash
./cyoa_1 <path_to_input_file>
```

- Output will be written to `maze.out` in the current working directory.
- Exit codes:
  - `0` — solution found and written to `maze.out`
  - `1` — no path found from `S` to `E`
  - `2` — input file could not be opened
  - `3` — no input filename provided

Input file format
-----------------
- Plain ASCII text file.
- N lines, each exactly M characters (columns). Trailing newline may leave an empty final line which is ignored.
- Valid characters:
  - `#` — wall (impassable)
  - (space) — open path
  - `S` — start (exactly one expected)
  - `E` — end (exactly one expected)
- The program expects `S` and `E` present in the maze. If missing, behavior may be unpredictable.

Output file format
------------------
- `maze.out` mirrors input dimensions and characters.
- The solution path cells (excluding `S` and `E`) are replaced with direction symbols:
  - `<` left, `>` right, `^` up, `v` down — these symbols point from the current cell toward the next cell on the route to `E`.
- Explored cells that are not on the final path are replaced with `.`.
- `S`, `E`, `#`, and remaining spaces are preserved as appropriate.

Algorithm
-----------------
- BFS from the `S` cell to discover the shortest path to `E`.
- Each visited cell stores a parent pointer (row/col) so the path can be reconstructed when `E` is found.
- After reconstructing the path, the solver writes directional symbols in S→E order and marks other visited cells with `.`.

Notes
-------------------
- Maze size constants are defined in `CYOA1.c`:
  - `MAX_ROWS` and `MAX_COLS` (default: 200).
- For very large mazes increase `MAX_ROWS` and `MAX_COLS` and recompile. Beware memory and queue size implications — the BFS queue is sized as `MAX_ROWS * MAX_COLS`.
- The program does not verify the count of `S`/`E` beyond detecting positions while reading; ensure the input contains one `S` and one `E`.

Example
-------
Compile:
```bash
make
```

Run:
```bash
./cyoa_1 example_1.dat
```
output -> maze.out

