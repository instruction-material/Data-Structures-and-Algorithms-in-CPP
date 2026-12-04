# Minimum-hop graph route

Use breadth-first search on a graph whose neighbor indices are valid. Return the route including start and goal. Return an empty route for an unreachable goal or invalid endpoint. Enqueue each vertex once and follow recorded parents backwards.

Starting at 0, enqueue neighbors 1 then 2. Vertex 1 first discovers 3, so the route from 0 to 3 is [0, 1, 3].

Build from the selected role folder with `c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o app`. Then run `./app`. The supplied cases should pass after the implementation is complete. Add one new case with a predicted result.

Start with `starter/`, then compare the completed exercise with `solution/`.
