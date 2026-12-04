# Whole-tree BST validation

Check strict binary search ordering throughout the tree. Carry an exclusive lower and upper bound into recursive calls. Use absent bounds at the root so the lowest and highest int values remain valid keys. Duplicate keys are invalid.

A node with value 12 to the right of 5 still violates the tree when 5 is in the left subtree of the root 10. The inherited upper bound detects this.

Build from the selected role folder with `c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o app`. Then run `./app`. The supplied cases should pass after the implementation is complete. Add one new case with a predicted result.

Start with `starter/`, then compare the completed exercise with `solution/`.
