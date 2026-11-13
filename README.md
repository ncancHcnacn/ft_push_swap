*This project has been created as part of the 42 curriculum by ncanchel, comaheux.*

# push_swap

## Table of contents

1. [Description](#description)
2. [Instructions](#instructions)
3. [Sorting strategies](#sorting-strategies)
4. [Benchmarks](#benchmarks)
5. [Resources](#resources)

---

## Description

**push_swap** is a sorting project in which a list of integers must be sorted using two stacks (`a` and `b`) and a restricted set of operations, while printing the **smallest possible list of operations**.

The program:

- receives a stack `a` as a list of integers (the first argument is the top of the stack);
- sorts it so that the smallest number ends up at the top of `a`;
- prints the operations used, one per line.

### Allowed operations

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top of `b` onto `a` / the top of `a` onto `b` |
| `ra` / `rb` / `rr` | Rotate `a` / `b` / both (first element becomes last) |
| `rra` / `rrb` / `rrr` | Reverse rotate `a` / `b` / both (last element becomes first) |

### Disorder

The **disorder** is a value between `0` (already sorted) and `1` (completely reversed): the ratio between the number of inverted pairs (`i < j` and `a[i] > a[j]`) and the total number of pairs. It is displayed as a percentage with two decimals in benchmark mode.

---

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
./push_swap 2 1 3 6 5 8                  # adaptive (default)
./push_swap --simple 2 1 3 6 5 8
./push_swap --medium 2 1 3 6 5 8
./push_swap --complex 2 1 3 6 5 8
./push_swap --adaptive 2 1 3 6 5 8
./push_swap --bench --adaptive 2 1 3 6 5 8
```

A list passed as a single quoted argument also works:

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG
./push_swap --complex "324 534 1243 534 23"
```

| Flag | Strategy | Complexity |
|------|----------|------------|
| `--simple` | Cheapest-move insertion | O(n²) worst case |
| `--medium` | Chunk sort (√n chunks) | O(n√n) |
| `--complex` | Radix sort | O(n log n) |
| `--adaptive` | Chooses an algorithm from the computed disorder (**default**) | depends on disorder |
| `--bench` | Prints statistics on stderr (combinable with any of the above) | – |

Any selector flag works regardless of the input size or disorder.

### Benchmark mode

With `--bench`, the program prints on **stderr**, after sorting:

- the computed disorder (percentage, two decimals);
- the name of the strategy used and its theoretical complexity class;
- the total number of operations;
- the count of each operation type (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`).

Nothing is printed on stderr when the flag is absent.

### Error handling and edge cases

- No arguments: nothing is displayed and the prompt is given back.
- On error, `Error` followed by `\n` is printed on the standard error. Errors include non-integer arguments, integers outside the `int` range, and duplicate values.
- Global variables are forbidden.

### Quick checks

```bash
./push_swap 1 2 2            # -> Error (stderr)
./push_swap 1 two 3          # -> Error (stderr)
./push_swap                  # -> no output
./push_swap 3 2 1 | wc -l    # number of operations
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
```

---

## Sorting strategies

All strategies start with the same step: the **low list sort**, which handles tiny stacks. If the stack is sorted afterwards, the algorithm stops immediately.

### Low list sort (≤ 5 elements)

Hard-coded handling of the smallest stacks, shared by `--simple`, `--medium` and `--complex`.

| Stack size | Method | Operations |
|------------|--------|------------|
| 1 | nothing to do | 0 |
| 2 | `sa` | 1 |
| 3 | the positions of the minimum and the maximum identify the permutation; one of five fixed sequences of `sa` / `ra` / `rra` is applied (nothing if already sorted) | 0 to 2 (average 1.17) |
| 4 | not handled here: the selected algorithm takes over | – |
| 5 | the 2 smallest values are rotated to the top (`ra` or `rra`, whichever is shorter) and pushed to `b`; the 3 remaining ones are sorted with the size-3 routine; then `pa` twice | up to 10 (average 7.37) |

Figures for sizes 3 and 5 are exact: they were measured over **all** permutations (6 and 120).

### Simple — cheapest-move insertion, O(n²) worst case

A greedy "cheapest push" algorithm:

1. one element is pushed to `b` to seed it;
2. while `a` holds more than 3 elements (and is not already sorted), every element of `a` is given a **target** in `b`: the largest value in `b` that is smaller than it (or the maximum of `b` if there is none), so that `b` stays sorted in descending order;
3. the **cost** of an element is the number of rotations needed to bring it to the top of `a` plus the number needed to bring its target to the top of `b`; each stack is rotated in the shorter direction (`ra`/`rra`, `rb`/`rrb`, decided from the median of the stack);
4. the cheapest element is moved: `rr` / `rrr` are used when both stacks rotate in the same direction, then the remaining rotations are done, then `pb`;
5. the 3 elements left in `a` are sorted with a fixed routine (`ra`/`rra` + `sa`);
6. while `b` is not empty, the target of its top element is found in `a` (the smallest value of `a` that is larger than it, or the minimum of `a`), `a` is rotated to it and the element is pushed back with `pa`;
7. finally the minimum is brought to the top of `a`.

Each element can cost up to O(n) rotations, hence O(n²) operations in the worst case; choosing the cheapest element each time keeps the real average much lower (see the benchmarks).

### Medium — chunk sort, O(n√n)

Values are first replaced by their **rank**. The ranks are split into windows (chunks) of `√n` elements (integer square root of the stack size; **45 for n = 500**, a value tuned by hand):

1. for each chunk in increasing order, the elements of `a` whose rank belongs to the current chunk are pushed to `b`. To reach the next element of the chunk, `a` is rotated with `ra` or `rra`, whichever direction is shorter;
2. an element from the lower half of its chunk is flagged: the next rotation is merged with a `rb` (`ra` + `rb` → `rr`), or a `rb` is done before the next `pb`, so that the lower half of each chunk sinks to the bottom of `b`;
3. the window moves to the next chunk once `b` holds every rank up to the end of the current one;
4. once everything is in `b`, the element with the highest rank is repeatedly brought to the top of `b` (`rb` / `rrb`, whichever is shorter) and pushed back with `pa`, which leaves `a` sorted.

With `√n` chunks of `√n` elements, each element is moved with a cost of about O(√n) rotations, giving O(n√n) overall.

### Complex — radix sort, O(n log n)

A binary **LSD radix sort** applied on the ranks of the values. For each bit, from the least significant to the most significant, the elements whose bit is `0` are pushed to `b` (`pb`) and the others are rotated in `a` (`ra`); `b` is then pushed back to `a` (`pa`). The number of passes is the bit length of `n − 1` (`⌈log₂(n)⌉`) and each pass costs O(n) operations, hence O(n log n). Since the algorithm only looks at the ranks, its number of operations does not depend on the initial order of the list (unless it is already sorted).

### Adaptive

The adaptive strategy computes the disorder of the input and selects the most suitable algorithm among the three above (see the [benchmarks](#benchmarks) for why no single algorithm is always the best).

---

## Benchmarks

### Method

Values are the **total number of operations** needed to sort a list of distinct integers. Each cell shows `average (min–max)`:

- **100 lists** for n = 100, **20 lists** for n = 500, for each disorder level (the generated lists match the requested disorder within ±0.01);
- every run was checked: the final stack `a` is sorted and `b` is empty;
- the figures were obtained by running the **real sorting functions** of the project (compiled with a small harness that counts the operations); `tools/bench.py` runs the final binary (`--bench`) for the same experiment.

```bash
python3 tools/bench.py ./push_swap 100 20   # 100 numbers, 20 lists per disorder level
python3 tools/bench.py ./push_swap 500 20   # 500 numbers
```

### 100 numbers

| Disorder | `--simple` | `--medium` | `--complex` |
|---|---|---|---|
| 0.05 | 443 (378–518) | **433** (398–469) | 1084 (1084–1084) |
| 0.15 | **522** (450–578) | 580 (521–647) | 1084 (1084–1084) |
| 0.30 | **579** (513–631) | 720 (650–763) | 1084 (1084–1084) |
| 0.50 | **583** (523–643) | 749 (686–799) | 1084 (1084–1084) |
| 0.75 | **559** (500–622) | 718 (645–810) | 1084 (1084–1084) |

### 500 numbers

| Disorder | `--simple` | `--medium` | `--complex` |
|---|---|---|---|
| 0.05 | **3391** (3160–3683) | 3848 (3589–4011) | 6784 (6784–6784) |
| 0.15 | **4406** (4156–4710) | 5018 (4558–5446) | 6784 (6784–6784) |
| 0.30 | **5174** (4978–5367) | 5489 (5358–5712) | 6784 (6784–6784) |
| 0.50 | **5397** (5134–5650) | 5585 (5371–5758) | 6784 (6784–6784) |
| 0.75 | **5077** (4804–5284) | 5708 (5597–5806) | 6784 (6784–6784) |

### Bigger stacks (random lists)

| n | `--simple` | `--medium` | `--complex` |
|---|---|---|---|
| 100 | **578** | 750 | 1084 |
| 500 | **5430** | 5612 | 6784 |
| 1000 | 14589 | 20271 | 15068 |
| 2000 | 38797 | 55877 | **33136** |

(n = 100 and 500: averages over the 100 / 20 lists above; n = 1000: 5 lists; n = 2000: 3 lists.)

### Observations

- **`--simple`** is the best strategy for 100 and 500 numbers at almost every disorder level. It benefits from the existing order: 443 operations on a nearly sorted list of 100 numbers against 583 on a random one, and 3391 against 5397 for 500 numbers. For 100 numbers it uses 46 % to 59 % fewer operations than `--complex`.
- **`--medium`** is on par with `--simple` on nearly sorted lists of 100 numbers (433 against 443) but falls behind as the disorder grows (about 29 % more operations at disorder 0.5). It stays far cheaper than `--complex` up to 500 numbers (16 % to 43 % fewer operations at n = 500). Its chunk size is only tuned for n = 500 (45); at n = 1000 and 2000, the plain `√n` rule makes it the worst of the three.
- **`--complex`** always produces the same number of operations for a given size (1084 for 100 numbers, 6784 for 500), whatever the disorder. It has a high fixed cost on small stacks but the best growth: it catches up with `--simple` at around 1000 numbers and is the best one at 2000.
- **Size 4** is the weak point of the low list sort: it is not hard-coded, so the selected algorithm handles it (averages over the 24 permutations: simple 4.58, medium 10.67, complex 11.50 operations).
- These results are the reason for the **adaptive** strategy: no single algorithm is the best at every size and disorder level.

### Efficiency and complexity

The table compares the cost when the stack is 5 times bigger (random lists). The gap with the theoretical expectation comes from lower-order terms that matter at these sizes. `--simple` grows far slower than its O(n²) worst case, because the cheapest element is chosen at each step.

| Algorithm | n = 100 | n = 500 | Observed ×(500/100) | Expected ×(500/100) |
|---|---|---|---|---|
| `--simple` O(n²) worst case | 578 | 5430 | ×9.4 | ×25.0 |
| `--medium` O(n√n) | 750 | 5612 | ×7.5 | ×11.2 |
| `--complex` O(n log n) | 1084 | 6784 | ×6.3 | ×6.7 |

![Measured operations and fitted complexity curves](docs/complexity.png)

### `--adaptive`

*(To complete: measurements of the adaptive strategy with `tools/bench.py`, same method as above.)*

---

## Resources

### References

- [Sorting algorithms overview (Wikipedia)](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort (Wikipedia)](https://en.wikipedia.org/wiki/Selection_sort)
- [Bucket sort (Wikipedia)](https://en.wikipedia.org/wiki/Bucket_sort)
- [Stack (abstract data type)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- Visualizers and articles about push_swap strategies shared by the 42 community
- The 42 subject for push_swap and the 42 Norm

### Use of AI

AI (Claude) was used as a support tool, never as a replacement for understanding:

- **Finding errors and debugging**: spotting logic bugs, memory issues and crashes in our code.
- **Help generation**: explaining sorting concepts, complexity classes and push_swap strategies.
- **Tests**: generating test cases and the benchmark scripts (`tools/bench.py`).
- **Makefile**: drafting and fixing the Makefile (rules, bonus target, no relink).
- **Number generator**: script producing random lists of distinct integers with a chosen disorder level.
- **README**: structuring this README, computing the benchmark tables and the complexity graph.

All code was written, understood, and validated by the project authors.
