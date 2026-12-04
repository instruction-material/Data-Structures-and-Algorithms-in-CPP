# Linked stack pop

Complete pop for a linked stack. Return an empty optional if the stack is empty, otherwise transfer the top value and make its successor the new head. The reference supports strings and move-only values.

After pushing first, then second, the head owns second and its next pointer owns first. Popping second transfers both the result and the remaining chain to their new owners.

Build from the selected role folder with `c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o app`. Then run `./app`. The supplied cases should pass after the implementation is complete. Add one new case with a predicted result.

Start with `starter/`, then compare the completed exercise with `solution/`.
