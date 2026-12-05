# Data Structures (UCS301)

This repository contains C++ implementations for Data Structures lab assignments.

## Lab Assignment 3: Stacks

Located in [`Lab_Assignment_3_Stacks/`](./Lab_Assignment_3_Stacks):

1. [`q1_stack_array_menu.cpp`](./Lab_Assignment_3_Stacks/q1_stack_array_menu.cpp) — Menu-driven array-based stack demonstrating `push()`, `pop()`, `isEmpty()`, `isFull()`, `display()`, and `peek()`.
2. [`q2_reverse_string_stack.cpp`](./Lab_Assignment_3_Stacks/q2_reverse_string_stack.cpp) — Reverses an input string using a stack.
3. [`q3_balanced_parentheses.cpp`](./Lab_Assignment_3_Stacks/q3_balanced_parentheses.cpp) — Checks whether an expression has balanced parentheses (`()`, `{}`, `[]`).
4. [`q4_infix_to_postfix.cpp`](./Lab_Assignment_3_Stacks/q4_infix_to_postfix.cpp) — Converts an infix expression into a postfix expression using operator precedence and associativity.
5. [`q5_postfix_evaluation.cpp`](./Lab_Assignment_3_Stacks/q5_postfix_evaluation.cpp) — Evaluates a postfix expression (supports both compact single-digit expressions and space-separated multi-digit tokens).

### Compile & Run (Example)

```bash
g++ -std=c++14 -Wall -Wextra Lab_Assignment_3_Stacks/q1_stack_array_menu.cpp -o q1.exe
./q1.exe
```

## Lab Assignment 4: Queues

Located in [`Lab_Assignment_4_Queues/`](./Lab_Assignment_4_Queues):

1. [`q1_simple_queue_menu.cpp`](./Lab_Assignment_4_Queues/q1_simple_queue_menu.cpp) — Menu-driven array-based simple queue demonstrating `enqueue()`, `dequeue()`, `isEmpty()`, `isFull()`, `display()`, and `peek()`.
2. [`q2_circular_queue_menu.cpp`](./Lab_Assignment_4_Queues/q2_circular_queue_menu.cpp) — Menu-driven circular queue demonstrating `enqueue()`, `dequeue()`, `isEmpty()`, `isFull()`, `display()`, and `peek()`.
3. [`q3_interleave_queue.cpp`](./Lab_Assignment_4_Queues/q3_interleave_queue.cpp) — Interleaves the first half of a queue with its second half.
4. [`q4_first_non_repeating_char.cpp`](./Lab_Assignment_4_Queues/q4_first_non_repeating_char.cpp) — Finds the first non-repeating character at each step in a character stream using a queue.
5. [`q5_stack_using_queues.cpp`](./Lab_Assignment_4_Queues/q5_stack_using_queues.cpp) — Implements a stack using (a) two queues and (b) one queue.

## Lab Assignment 9: Graphs

Located in [`Lab_Assignment_9_Graphs/`](./Lab_Assignment_9_Graphs):

1. [`q1_bfs.cpp`](./Lab_Assignment_9_Graphs/q1_bfs.cpp) — Breadth First Search (BFS) traversal from a starting vertex.
2. [`q2_dfs.cpp`](./Lab_Assignment_9_Graphs/q2_dfs.cpp) — Depth First Search (DFS) traversal from a starting vertex.
3. [`q3_mst_kruskal_prim.cpp`](./Lab_Assignment_9_Graphs/q3_mst_kruskal_prim.cpp) — Minimum Spanning Tree using both Kruskal's (Union-Find) and Prim's (min-heap) algorithms.
4. [`q4_dijkstra.cpp`](./Lab_Assignment_9_Graphs/q4_dijkstra.cpp) — Dijkstra's shortest path algorithm with distance and path reconstruction.
