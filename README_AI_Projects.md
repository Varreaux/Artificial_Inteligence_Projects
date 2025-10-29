# Artificial Intelligence Projects

A collection of AI algorithms and problem-solving implementations, including pathfinding, constraint satisfaction, and heuristic search techniques.

## 📋 Overview

This repository contains three classic AI problem-solving implementations:

- **A* Pathfinding Algorithm** - 8-directional grid pathfinding with angle-change penalties
- **Kropki Sudoku Solver** - Constraint Satisfaction Problem (CSP) solver for variant Sudoku puzzles
- **8-Puzzle Solver** - A* search implementation for the classic sliding tile puzzle

## 🔧 Technologies

- **C++** (Projects 1 & 2) - For high-performance pathfinding and CSP solving
- **Python** (Project 3) - For puzzle solving with clean, readable code

---

## 🗺️ Project 1: A* Pathfinding Algorithm

### Description
An implementation of the A* search algorithm for finding optimal paths on a 2D grid. Features 8-directional movement (N, NE, E, SE, S, SW, W, NW) with customizable angle-change penalties to encourage smoother paths.

### Key Features
- **8-directional movement** - Supports both orthogonal and diagonal moves
- **Angle-change penalty** - Configurable `k` parameter penalizes sharp turns
- **Euclidean distance heuristic** - Optimized pathfinding with admissible heuristics
- **Obstacle handling** - Navigates around blocked cells in the grid

### Input Format
- Grid dimensions: 30×50
- Grid values: `0` (traversable), `1` (obstacle), `5` (special traversable)
- Start and goal coordinates (x, y)
- Penalty constant `k` (entered via console)

### Output Format
- Solution depth (number of steps)
- Total nodes generated
- Sequence of actions (0-7 representing 8 directions)
- f-values along the path
- Final grid visualization with path marked

### How to Run
```bash
cd "AI project 1"
g++ -o pathfinder *.cpp
./pathfinder
# Enter k value when prompted
# Enter input filename (e.g., Input1.txt)
```

---

## 🔢 Project 2: Kropki Sudoku Solver (CSP)

### Description
A Constraint Satisfaction Problem solver for **Kropki Sudoku**, a variant that includes additional dot-based constraints between adjacent cells. Uses advanced CSP techniques including backtracking with heuristics, forward checking, and constraint propagation.

### Key Features
- **MRV (Minimum Remaining Values) heuristic** - Selects variables with the fewest remaining legal values
- **Degree heuristic** - Tie-breaker favoring variables with most constraints
- **Forward checking** - Prevents invalid assignments early through domain filtering
- **Constraint propagation** - Maintains arc-consistency during search
- **Kropki constraints** - Handles white dots (consecutive) and black dots (double/half) between neighbors

### Input Format
- 9×9 Sudoku grid (0 = empty cell, 1-9 = filled cells)
- Row constraints (8 values per row, 0/1/2 for no dot/white dot/black dot)
- Column constraints (9 values per column, same encoding)

### Output Format
- Solved 9×9 grid
- Output file: `Output_for_[input_filename]`

### How to Run
```bash
cd "AI project 2"
g++ -o sudoku *.cpp
./sudoku
# Enter input filename when prompted
```

---

## 🧩 Project 3: 8-Puzzle Solver (A*)

### Description
An A* search implementation for solving the classic **8-puzzle problem** (3×3 sliding tile puzzle). Supports two heuristic functions: Manhattan distance and a combination of Manhattan distance with Linear Conflict penalties.

### Key Features
- **Two heuristic options:**
  - **h1**: Manhattan distance only
  - **h2**: Manhattan distance + Linear Conflict (more informed)
- **Graph search** - Avoids revisiting states
- **Optimal solutions** - Guarantees shortest path when using admissible heuristics
- **Output analysis** - Reports solution depth and nodes generated

### Input Format (7 lines)
```
Line 1-3: Initial board (3×3 grid, 0-8, with 0 = blank)
Line 4:   Blank line
Line 5-7: Goal board (3×3 grid, same format)
```

### Output Format (12 lines)
```
Line 1-3: Initial board (copied)
Line 4:   Blank line
Line 5-7: Goal board (copied)
Line 8:   Blank line
Line 9:   Solution depth d
Line 10:  Total nodes generated N
Line 11:  Solution actions (L R U D, space-separated)
Line 12:  f(n) values along solution path
```

### How to Run
```bash
cd "AI project 3"
python puzzle_solver.py input.txt output.txt --heuristic h1
# or
python puzzle_solver.py input.txt output.txt --heuristic h2
```

**Command-line arguments:**
- `input`: Path to input file
- `output`: Path to output file
- `--heuristic`: Choose `h1` (Manhattan) or `h2` (Manhattan + Linear Conflict)

---

## 📊 Algorithms & Techniques

### A* Search Algorithm
- **Admissible heuristics**: Guarantee optimal solutions
- **Priority queue**: Efficient frontier management
- **Graph search**: Prevents infinite loops in cyclic state spaces

### Constraint Satisfaction Problem (CSP)
- **Backtracking**: Systematic search with backtracking
- **Heuristic variable selection**: MRV + Degree heuristics
- **Forward checking**: Early constraint violation detection
- **Domain filtering**: Maintains constraint consistency

### Heuristic Search
- **Manhattan distance**: Sum of horizontal/vertical tile displacements
- **Linear Conflict**: Additional heuristic counting row/column inversions
- **Cost functions**: f(n) = g(n) + h(n) with optimal path guarantees

---

## 📁 Repository Structure

```
Artificial_Inteligence_Projects/
│
├── AI project 1/          # A* Pathfinding
│   ├── *.cpp             # Source files
│   ├── *.h               # Header files
│   └── Input*.txt        # Example input files
│
├── AI project 2/          # Kropki Sudoku Solver
│   ├── *.cpp             # Source files
│   └── Input*.txt        # Example input files
│
└── AI project 3/          # 8-Puzzle Solver
    ├── puzzle_solver.py  # Python implementation
    └── *.txt             # Example input files
```

---

## 🚀 Getting Started

1. **Clone the repository**
   ```bash
   git clone https://github.com/Varreaux/Artificial_Inteligence_Projects.git
   cd Artificial_Inteligence_Projects
   ```

2. **Project 1 & 2 (C++)**: Compile with any C++ compiler (g++, clang++)
   ```bash
   g++ -o program *.cpp
   ```

3. **Project 3 (Python)**: Requires Python 3.6+
   ```bash
   python puzzle_solver.py <input> <output> --heuristic h1
   ```

---

## 📝 Notes

- All projects require input files in the specified format
- Output files are generated in the same directory as the executable
- Projects 1 and 2 prompt for input filenames interactively
- Project 3 uses command-line arguments

---

## 👤 Author

**Morgan Waddington**
- Master's in Computer Science @ NYU
- Focus: AI, Machine Learning, Algorithms

---

## 📄 License

This repository contains educational implementations of classic AI algorithms.

---

## 🔗 Related

Check out my portfolio: [Portfolio Website](https://morganwaddington.github.io)

