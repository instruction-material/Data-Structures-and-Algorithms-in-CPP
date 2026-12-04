# Deterministic search workload

Compare the number of visited elements for ordinary linear search and midpoint binary search over the same sorted input and query sequence. Count one visit each time a search inspects an element. Include hits and misses. Record these counts before drawing a performance conclusion.

For [1, 3, 5, 7, 9, 11, 13] and queries [1, 7, 13, 2], linear search visits 19 elements and binary search visits 10. Searching only for 1 instead gives 1 and 3.

Build from the selected role folder with `c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o app`. Then run `./app`. The supplied cases should pass after the implementation is complete. Add one new case with a predicted result.

Start with `starter/`, then compare the completed exercise with `solution/`.
