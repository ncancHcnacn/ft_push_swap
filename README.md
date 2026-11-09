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

### Disorder

The **disorder** is a value between `0` (already sorted) and `1` (completely reversed). It is computed as the ratio between the number of inverted pairs (`i < j` and `a[i] > a[j]`) and the total number of pairs. It is displayed as a percentage with two decimals in benchmark mode.

### Strategies

The binary embeds four sorting strategies, selectable with an optional flag:

| Flag | Strategy | Complexity |
|------|----------|------------|
| `--simple` | Min/max extraction | O(n²) |
| `--medium` | Chunk sort (√n chunks) | O(n√n) |
| `--complex` | Radix sort | O(n log n) |
| `--adaptive` | Adaptive algorithm based on the computed disorder (**default** when no flag is given) | depends on disorder |

Any selector flag works regardless of the input size or disorder.

#### Simple — min/max extraction, O(n²)

At each turn, the algorithm looks at the position of the current **minimum** and **maximum** of stack `a` and picks whichever is the closest to the top (using `ra` or `rra` depending on which direction is shorter):

- if it is the minimum, it is pushed to `b` with `pb`;
- if it is the maximum, it is pushed to `b` with `pb` followed by `rb`, so that the maximums accumulate at the bottom of `b`.

Once `a` is empty, the maximum is brought to the top of `b` and everything is pushed back to `a` with `pa`, which leaves `a` sorted. Each extraction costs up to O(n) rotations and is repeated about n/2 times, hence O(n²).

#### Medium — chunk sort, O(n√n)

Values are first replaced by their **rank**. The ranks are then split into chunks of size `√n` (computed from the stack size):

1. for each chunk in increasing order, the elements whose rank belongs to the current chunk are pushed to `b` (`pb`, or `ra` to skip an element outside the chunk);
2. once everything is in `b`, the element with the highest rank is repeatedly brought to the top of `b` (`rb` / `rrb`, whichever is shorter) and pushed back to `a` with `pa`.

With `√n` chunks of `√n` elements, each element is moved with a cost of about O(√n) rotations, giving O(n√n) overall.

#### Complex — radix sort, O(n log n)

A binary **LSD radix sort** applied on the ranks of the values. For each bit, from the least significant to the most significant, the elements whose bit is `0` are pushed to `b` (`pb`) and the others are rotated in `a` (`ra`); `b` is then pushed back to `a` (`pa`). The number of passes is `⌈log₂(n)⌉` and each pass costs O(n) operations, hence O(n log n). Its number of operations is almost independent of the initial disorder.

#### Adaptive

The adaptive strategy computes the disorder of the input and selects the most suitable algorithm among the three above.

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

## Benchmarks

All measurements below were made on lists of **100 distinct integers**, with several random lists generated for each disorder level. Values are the **total number of operations** printed by `--bench`.

### `--simple` (min/max extraction, O(n²))

| Disorder | Measured operations | Average |
|----------|---------------------|---------|
| 0.05 | 335, 651, 321, 562, 275 | ≈ 429 |
| 0.15 | 470, 522, 718, 557 | ≈ 567 |
| 0.30 | 571, 622, 510, 639, 571 | ≈ 583 |
| 0.50 | 1080, 1050, 1084, 1050 | ≈ 1066 |
| 0.75 | 1100, 1100 | 1100 |

**Observations**

- The cost grows with the disorder, from roughly 300–600 operations on nearly sorted lists to about 1100 on heavily disordered ones.
- Past a disorder of about 0.5, the count stabilizes around 1050–1100 operations: this is the practical worst case observed for 100 numbers, which is consistent with the quadratic nature of the algorithm (it does not exploit the existing order of the list).
- At low disorder, results vary a lot from one list to another (275 to 651 at 0.05), because the position of the extremes in the list matters more than the global disorder.

### `--medium` (chunk sort, O(n√n))

*(To be completed.)*

### `--complex` (radix sort, O(n log n))

*(To be completed.)*

### `--adaptive`

*(To be completed.)*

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

- **README writing**: drafting and structuring this README from the subject requirements and from the algorithm descriptions and benchmark data provided by the authors.
- *(Add here any other task, for example: explaining sorting concepts, brainstorming test cases, reviewing code. Specify which parts of the project were concerned.)*

All code was written, understood, and validated by the project authors.
