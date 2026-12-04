# Signed subset search

For a small list of signed integers, decide whether a subset sums to the target. Each position may be used once. At each step take or skip the current value, then advance the index. Keep supplied or new cases to at most 16 entries with int values and int-range initial targets.

The target 3 is reached from [5, -2, 8] by taking 5, then taking -2. Stopping when the remaining target first becomes negative would miss this solution.

Build from the selected role folder with `c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o app`. Then run `./app`. The supplied cases should pass after the implementation is complete. Add one new case with a predicted result.

Start with `starter/`, then compare the completed exercise with `solution/`.
