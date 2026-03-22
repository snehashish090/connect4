# Connect4 Q-Learning (C++)

A simple Connect4 project in C++ where an AI agent learns using **Q-learning** and then plays against a human in the terminal.

## Features

- 6x7 Connect4 board implementation
- Win detection (horizontal, vertical, diagonal)
- Q-learning training loop with epsilon-greedy exploration
- Q-table persistence to JSON (`qtable.json`)
- Human vs AI terminal gameplay

## Project Structure

- `Model.cpp` – training loop, Q-table logic, save/load, and `main()`
- `Board.h` – board state, move logic, winner detection, printing
- `json.hpp` – single-header `nlohmann/json` dependency
- `qtable.json` – saved learned Q-values

## Prerequisites

- Linux (or any system with a C++ compiler)
- `g++` with C++17 support

Check compiler:

```bash
g++ --version
```

## Build

From the project root:

```bash
g++ -std=c++17 -O2 Model.cpp -o connect4
```

## Run

```bash
./connect4
```

## Runtime Behavior

Current `main()` flow in `Model.cpp`:

1. Seeds RNG
2. Loads `qtable.json` if present
3. Trains for **500,000 episodes**
4. Saves `qtable.json`
5. Starts interactive human-vs-AI games

### Controls

- You are player `1` (Red)
- AI is player `-1` (Blue)
- Enter a column number from `0` to `6`

## Notes

- First run can be slow due to training.
- The Q-table can grow large over time.
- If `qtable.json` is missing or invalid, training starts from scratch.

## Quick Tweaks

To speed up experimentation, reduce training episodes in `main()`:

```cpp
model.train(500000);
```

For example, try `50000` during development.
