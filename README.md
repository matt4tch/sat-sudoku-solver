# SAT Sudoku Solver

A C++ command-line Sudoku solver that translates puzzles into Boolean
satisfiability problems, solves them with MiniSAT, and decodes satisfying
assignments back into completed Sudoku grids.

The project includes two SAT encodings:

- **Minimal encoding:** 8,829 base clauses for the core Sudoku constraints.
- **Extended encoding:** 11,988 base clauses with additional constraints that
  reduce SAT solver search at the cost of a larger formula.

## Why This Project

This project demonstrates a classic constraint-solving workflow:

1. Model a structured problem as propositional variables.
2. Emit the model in DIMACS CNF format.
3. Use a production SAT solver to find a satisfying assignment.
4. Decode the assignment into a domain-level solution.
5. Benchmark how different encodings affect solver behavior.

The extended encoding substantially reduces conflicts and decisions on both
easy and hard puzzles. On the included hard `top95` set, it reduced average
conflicts from about 147 to 11 and average decisions from about 259 to 24 in
the original benchmark run.

## Requirements

- C++17 compiler
- `make`
- [MiniSAT](http://minisat.se/) available on `PATH`

On macOS with Homebrew:

```sh
brew install minisat
```

## Build

```sh
make
```

This creates:

- `bin/sudoku-to-sat-minimal`
- `bin/sudoku-to-sat-extended`
- `bin/sat-to-sudoku`
- `bin/benchmark-project-euler`
- `bin/benchmark-top95`
- `bin/generate-minimal-encoding`
- `bin/generate-extended-encoding`

## Usage

Input puzzles are plain 9x9 grids. Digits `1` through `9` are givens; `0` or
`.` can be used for blank cells.

Example:

```txt
003020600
900305001
001806400
008102900
700000008
006708200
002609500
800203009
005010300
```

Solve with the minimal encoding:

```sh
bin/sudoku-to-sat-minimal < puzzle.txt > puzzle.cnf
minisat puzzle.cnf puzzle.assign > puzzle.stats
bin/sat-to-sudoku < puzzle.assign
```

Solve with the extended encoding:

```sh
bin/sudoku-to-sat-extended < puzzle.txt > puzzle.cnf
minisat puzzle.cnf puzzle.assign > puzzle.stats
bin/sat-to-sudoku < puzzle.assign
```

## Benchmarks

The repository includes two datasets:

- `data/project_euler_easy.txt`: 50 puzzles from Project Euler problem 96.
- `data/top95_hard.txt`: 95 difficult puzzles from the MagicTour `top95` set.

Run the benchmark harnesses after building:

```sh
bin/benchmark-project-euler data/project_euler_easy.txt bin/sudoku-to-sat-minimal
bin/benchmark-project-euler data/project_euler_easy.txt bin/sudoku-to-sat-extended
bin/benchmark-top95 data/top95_hard.txt bin/sudoku-to-sat-minimal
bin/benchmark-top95 data/top95_hard.txt bin/sudoku-to-sat-extended
```

Each benchmark runs MiniSAT for every puzzle and reports average and worst-case
restarts, conflicts, decisions, propagations, conflict literals, and CPU time.

## CNF Templates

The encoders use pre-generated base CNF templates in `cnf/` so each solver run
only needs to append unit clauses for the puzzle givens.

Regenerate the templates with:

```sh
make regenerate-templates
```

## Project Layout

```txt
src/   C++ command-line tools
cnf/   pre-generated minimal and extended Sudoku CNF templates
data/  sample benchmark datasets
```

## Cleanup

```sh
make clean
```
