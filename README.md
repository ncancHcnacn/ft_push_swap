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

At each turn, the algorithm finds the **minimum** and the **maximum** of stack `a` and keeps the one located the closest to the top of the stack (smaller position). It is brought to the top with `ra` or `rra` (whichever direction is shorter), then:

- if it is the minimum, it is pushed to `b` with `pb`;
- if it is the maximum, it is pushed to `b` with `pb` followed by a rotation, so that the maximums accumulate at the bottom of `b`.

Once `a` is empty, the maximum is brought to the top of `b` (`rb` / `rrb`) and everything is pushed back to `a` with `pa`, which leaves `a` sorted. Each extraction costs up to O(n) rotations and is repeated n times in the worst case, hence O(n²).

#### Medium — chunk sort, O(n√n)

Values are first replaced by their **rank**. The ranks are then split into chunks of size `√n` (integer square root of the stack size):

1. for each chunk in increasing order, the elements whose rank belongs to the current chunk are pushed to `b` (`pb`, or `ra` to skip an element outside the chunk); the window moves to the next chunk once `b` holds every rank up to the end of the current one;
2. once everything is in `b`, the element with the highest rank is repeatedly brought to the top of `b` (`rb` / `rrb`, whichever is shorter) and pushed back to `a` with `pa`.

With `√n` chunks of `√n` elements, each element is moved with a cost of about O(√n) rotations, giving O(n√n) overall.

#### Complex — radix sort, O(n log n)

A binary **LSD radix sort** applied on the ranks of the values. For each bit, from the least significant to the most significant, the elements whose bit is `0` are pushed to `b` (`pb`) and the others are rotated in `a` (`ra`); `b` is then pushed back to `a` (`pa`). The number of passes is `⌈log₂(n)⌉` and each pass costs O(n) operations, hence O(n log n). Since the algorithm only looks at the ranks, its number of operations does not depend on the initial order of the list.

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
make bonus  # builds the checker
make clean  # removes object files
make fclean # removes object files and the binaries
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
./push_swap --complex "324 534 1243 534 23"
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

### Method

Values are the **total number of operations** needed to sort a list of distinct integers. For each disorder level, many random lists were generated (**100 lists for n = 100, 20 lists for n = 500**) and each cell shows `average (min–max)`. The figures were computed with `tools/sim.py`, a Python replica of the three algorithms that counts operations the same way as the program; `tools/bench.py` runs the real binary (`--bench`) for the same experiment.

```bash
python3 tools/bench.py ./push_swap 100 20   # 100 numbers, 20 lists per disorder level
python3 tools/bench.py ./push_swap 500 20   # 500 numbers
```

### 100 numbers

| Disorder | `--simple` | `--medium` | `--complex` |
|---|---|---|---|
| 0.05 | 685 (602–764) | 586 (520–644) | 1084 (1084–1084) |
| 0.15 | 1206 (971–1353) | 717 (659–762) | 1084 (1084–1084) |
| 0.30 | 1408 (1228–1571) | 778 (697–828) | 1084 (1084–1084) |
| 0.50 | 1391 (1226–1551) | 809 (755–854) | 1084 (1084–1084) |
| 0.75 | 1319 (1160–1487) | 843 (792–906) | 1084 (1084–1084) |

### 500 numbers

| Disorder | `--simple` | `--medium` | `--complex` |
|---|---|---|---|
| 0.05 | 10499 (9857–11345) | 6869 (6589–7073) | 6784 (6784–6784) |
| 0.15 | 23319 (21190–25825) | 7729 (7512–7939) | 6784 (6784–6784) |
| 0.30 | 28143 (26082–31361) | 8019 (7876–8186) | 6784 (6784–6784) |
| 0.50 | 28703 (27401–31829) | 8207 (8032–8401) | 6784 (6784–6784) |
| 0.75 | 27164 (25570–28535) | 8371 (8201–8559) | 6784 (6784–6784) |

### Observations

- **`--simple`** is the most expensive and the most sensitive to the input: about 700 operations on a nearly sorted list of 100 numbers, then 1200–1400 as soon as the disorder reaches 0.15, and it stabilizes (about 28 000 operations for 500 numbers) above 0.3. It does not exploit the existing order, hence the quadratic cost.
- **`--medium`** grows slowly with the disorder (586 → 843 for 100 numbers, 6869 → 8371 for 500) and is the best strategy on small and medium stacks: for 100 numbers it uses about 22 to 46 % fewer operations than `--complex`.
- **`--complex`** always produces the same number of operations for a given size (1084 for 100 numbers, 6784 for 500), whatever the disorder. It has a high fixed cost on small stacks but the best growth: it becomes better than `--medium` from roughly 400 numbers on random lists, and is already on par with it at 500 numbers on nearly sorted lists.
- These results are the reason for the **adaptive** strategy: no single algorithm is the best at every size and disorder level.

### Efficiency and complexity

The table compares the cost when the stack is 5 times bigger (random lists). The observed growth follows the theoretical complexity classes (the gap with the expectation comes from lower-order terms that matter at these sizes).

| Algorithm | n = 100 | n = 500 | Observed ×(500/100) | Expected ×(500/100) |
|---|---|---|---|---|
| `--simple` O(n²) | 1336 | 28330 | ×21.2 | ×25.0 |
| `--medium` O(n√n) | 802 | 8251 | ×10.3 | ×11.2 |
| `--complex` O(n log n) | 1084 | 6784 | ×6.3 | ×6.7 |

![Measured operations and fitted complexity curves](docs/complexity.png)

The left graph shows the measured average number of operations (dots) and the fitted curve `c·f(n)` of each complexity class (dashed). On the log-log graph on the right, the slope of each curve is its growth order: `--simple` is the steepest, `--complex` the flattest.

### `--adaptive`

*(To complete: measurements of the adaptive strategy with `tools/bench.py`, same method as above.)*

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

AI (Claude) was used as a support tool, never as a replacement for understanding:

- **Finding errors and debugging**: spotting logic bugs, memory issues and crashes in our code.
- **Help generation**: explaining sorting concepts, complexity classes and push_swap strategies.
- **Tests**: generating test cases and the benchmark scripts (`tools/bench.py`, `tools/sim.py`).
- **Makefile**: drafting and fixing the Makefile (rules, bonus target, no relink).
- **Number generator**: script producing random lists of distinct integers with a chosen disorder level.
- **README**: structuring this README, computing the benchmark tables and generating the complexity graph.

All code was written, understood, and validated by the project authors.
