*This project has been created as part of the 42 curriculum by login1[, login2[, login3]].*

# push_swap

## Description

**push_swap** is a sorting project in which a list of integers must be sorted using two stacks (`a` and `b`) and a restricted set of operations, while printing the **smallest possible list of operations**.

The goal is to write a program that:

- receives a stack `a` as a list of integers (the first argument is the top of the stack);
- sorts it so that the smallest number ends up at the top of `a`;
- prints the operations used, one per line (separated by `\n` and nothing else).

### Allowed operations

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top of `b` onto `a` / the top of `a` onto `b` |
| `ra` / `rb` / `rr` | Rotate `a` / `b` / both (first element becomes last) |
| `rra` / `rrb` / `rrr` | Reverse rotate `a` / `b` / both (last element becomes first) |

### Strategies

The binary embeds four sorting strategies, selectable with an optional flag:

| Flag | Strategy | Complexity |
|------|----------|------------|
| `--simple` | Simple algorithm | O(n²) |
| `--medium` | Medium algorithm | O(n√n) |
| `--complex` | Complex algorithm | O(n log n) |
| `--adaptive` | Adaptive algorithm based on the computed disorder (**default** when no flag is given) | depends on disorder |

Any selector flag works regardless of the input size or disorder.

### Benchmark mode

With `--bench`, the program prints on **stderr**, after sorting:

- the computed disorder (as a percentage with two decimals);
- the name of the strategy used and its theoretical complexity class;
- the total number of operations;
- the count of each operation type (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`).

Nothing is printed on stderr when the flag is absent.

### Error handling and edge cases

- No arguments: nothing is displayed and the prompt is given back.
- On error, `Error` followed by `\n` is printed on the standard error. Errors include non-integer arguments, integers outside the valid `int` range, and duplicate values.
- Global variables are forbidden.

## Instructions

### Compilation

```bash
make        # builds the push_swap binary
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

The Makefile does not relink if nothing has changed.

### Execution

```bash
./push_swap 2 1 3 6 5 8
./push_swap --simple 2 1 3 6 5 8
./push_swap --medium 2 1 3 6 5 8
./push_swap --complex 2 1 3 6 5 8
./push_swap --adaptive 2 1 3 6 5 8
./push_swap --bench --adaptive 2 1 3 6 5 8
```

A list passed as a single quoted argument can also be used:

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG
```

### Quick checks

```bash
./push_swap 1 2 2            # -> Error (stderr)
./push_swap 1 two 3          # -> Error (stderr)
./push_swap                  # -> no output
./push_swap 3 2 1 | wc -l    # number of operations
```

If a checker is available, the output can be verified with:

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
```

## Resources

### References

- [Sorting algorithms overview (Wikipedia)](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort (Wikipedia)](https://en.wikipedia.org/wiki/Selection_sort)
- [Bucket sort (Wikipedia)](https://en.wikipedia.org/wiki/Bucket_sort)
- [Stack (abstract data type)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- [Visualizers and articles about push_swap strategies shared by the 42 community]
- The 42 subject for push_swap and the 42 Norm.

### Use of AI

> To be completed honestly by the project authors before submission.

AI was used for the following tasks:

- **README writing**: drafting and structuring this README from the subject requirements.
- *(Add here any other task, for example: explaining sorting concepts, brainstorming test cases, reviewing code. Specify which parts of the project were concerned.)*

All code was written, understood, and validated by the project authors.
