# Longest increasing run

Find the first longest contiguous strictly increasing run. Return its zero-based start and length, or {0, 0} for an empty vector. Track the current run and the best seen so far. Equality starts a new run, and ties keep the previous best.

For [4, 2, 3, 3, 5, 6], the equal 3 restarts the run at index 3. The tail [3, 5, 6] then wins with length 3.

Build from the selected role folder with `c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o app`. Then run `./app`. The supplied cases should pass after the implementation is complete. Add one new case with a predicted result.

Start with `starter/`, then compare the completed exercise with `solution/`.
