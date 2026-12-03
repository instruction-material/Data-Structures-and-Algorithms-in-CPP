# DSCPP9 Performance Benchmarks

Compare the same set operations across a standard ordered set, a standard
hash set, a singly linked set, an unbalanced BST, and an AVL tree. Each set
stores a value once. Removing a present value returns true, and removing a
missing value returns false.

## Complete the learner project

The learner role provides the workload, correctness checks, timing harness,
and both standard-container baselines. Adapt the linked list, BST, and AVL
tree from DSCPP6–8. Give each collection `add(int)`, `contains(int) const`,
and `remove(int)` and preserve node ownership. Use a separate object per
trial. Add all three types to the correctness gate and report calls at the
marked locations in `main.cpp`. Once every type is checked, replace the
unfinished status and diagnostic with a successful check result.

Work first in the learner role. To run the project outside the site IDE,
download and extract its ZIP, then build from the selected role folder:

```sh
c++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -g main.cpp -o benchmark-check
./benchmark-check --check
```

The untouched starter demonstrates the standard-container checks and
reports exit 78 for the unfinished custom comparisons. A completed role
returns 0 after all five sets pass. The independent `std::set` model checks
membership after every small-fixture update, including duplicates, a
two-child deletion, and a missing removal. It also checks a fresh empty
container. The separate reference role provides a complete comparison.

## Collect comparable samples

```sh
c++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -O2 -DNDEBUG main.cpp -o benchmark
./benchmark --check
./benchmark > timings.csv
```

The set sizes are 128, 512, and 2048. Ordered inserts use increasing keys.
The shuffled workload starts with the same keys and uses seed 42. Lookup
and removal batches alternate a present key with a missing key. Keep
the compiler and standard library in the record because shuffle output can
differ across library implementations. Every collection receives the same
workload on a given run. The program checks membership outside the timed
sections and verifies hit and removal counts.

Every collection gets one unreported warm-up and five recorded trials.
Each trial times insertion, lookup, and removal separately in nanoseconds
for the entire batch. Construction of the empty container and final
destruction are outside the measured operations. In the CSV, sample 0 is
the median and samples 1–5 are the raw times. Keep the original CSV and
record compiler version, build flags, machine, and operating system.

## Explain the result

Before running, draw the trees produced by inserting `1, 2, 3, 4, 5`.
Predict which operation changes most for the plain BST under ordered input
as the input grows. Compare the medians for the same operation and workload
and retain one observation that challenges the prediction. When comparing
different operations, divide by the number of calls if the question is
about average time per call. Change one workload property in a repeat and
report the result only for the measured implementations and environment.
