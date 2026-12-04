# Three-way partition

Partition a vector in place around a supplied pivot. Return the start and excluded end of the equal range. Keep all original values, including duplicates. Encountering a larger value swaps it with an unexamined value from the right, so that position still needs inspection.

The input [3, 1, 3, 4, 0, 3] has two smaller, three equal and one larger value. Its equal range is [2, 5). Order inside each region is unspecified.

Build from the selected role folder with `c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o app`. Then run `./app`. The supplied cases should pass after the implementation is complete. Add one new case with a predicted result.

Start with `starter/`, then compare the completed exercise with `solution/`.
