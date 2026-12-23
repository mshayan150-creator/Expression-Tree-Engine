# Expression Tree Engine & Priority Job Scheduler

Two command-line applications written in C, developed for CIS*2520 (Data Structures) at the University of Guelph. This project explores stack-based parsing, binary trees, recursive evaluation, breadth-first traversal, and priority queues.

## Expression Tree Engine

`A2Tree` converts postfix arithmetic expressions into dynamically allocated binary expression trees using a stack of node pointers.

- Recursive preorder and fully parenthesized inorder traversal.
- Queue-based level-order traversal (breadth-first search).
- Arithmetic evaluation with variable substitution (`x1` through `x9`).
- Detection of malformed expressions, undefined variables, and division by zero.
- Recursive memory cleanup, including partially constructed trees on parsing failure.

## Priority Job Scheduler

`A2Heap` processes job commands from a text file using an array-backed binary max-heap.

- Insert jobs with numeric priorities.
- Retrieve or remove the highest-priority job.
- Restore heap ordering using upheap and downheap operations.
- Display the final heap and handle empty-heap operations.

## Build

Requires Clang and Make. In a compatible terminal (Linux, macOS, or WSL):

```sh
make
```

Build individual programs with `make A2Tree` or `make A2Heap`. Remove build artifacts with `make clean`.

## Usage

### Expression engine

```sh
./A2Tree preorder 'x1 5.12 + x2 7.68 - * x3 /'
./A2Tree inorder 'x1 5.12 + x2 7.68 - * x3 /'
./A2Tree levelorder 'x1 5.12 + x2 7.68 - * x3 /'
./A2Tree calculate 'x1 2.00 *' 'x1=3.00'
```

The final command evaluates to `6.00`. Numeric expression tokens use the `Y.YY` format, and supported operators are `+`, `-`, `*`, and `/`.

### Job scheduler

Create a file named `jobs.txt` containing:

```text
INSERT compile 90
INSERT backup 40
PEEK
REMOVE
```

Run:

```sh
./A2Heap jobs.txt
```

Expected output:

```text
PEEK compile 90
REMOVE compile 90
HEAP 1
[0] backup 40
```

## Algorithm complexity

| Operation | Time complexity |
| --- | --- |
| Expression tree construction | O(n) |
| Tree traversal | O(n) |
| Expression evaluation (bounded variable set) | O(n) |
| Heap insertion | O(log n) |
| Heap maximum removal | O(log n) |
| Heap maximum lookup | O(1) |

Here, n denotes the number of expression tokens or jobs, as appropriate.

## Project structure

| Files | Responsibility |
| --- | --- |
| `A2Tree.c`, `A2Tree.h`, `A2Tree_functions.c` | Expression parsing, traversal, evaluation, and memory management |
| `A2Heap.c`, `A2Heap.h`, `A2Heap_functions.c` | File-driven job processing and max-heap operations |
| `Makefile` | Build configuration |

## Future improvements

- Dynamically resizing stack, queue, and heap storage.
- More comprehensive validation of job commands and variable assignments.
- Automated tests, memory-safety checks, and continuous integration.
- Support for additional operators and numeric formats.

## Author

Muhammad Shayan — Computer Science, University of Guelph.

Originally developed as an academic project in Fall 2026.
