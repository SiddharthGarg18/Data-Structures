# Data Structures (UCS301)

This repository contains C++ implementations for Data Structures lab assignments.

### Compile & Run (Example)

```bash
g++ -std=c++14 -Wall -Wextra Lab_Assignment_3_Stacks/q1_stack_array_menu.cpp -o q1.exe
./q1.exe
```

## Lab Assignment 1: Arrays

Located in [`Lab_Assignment_1_Arrays/`](./Lab_Assignment_1_Arrays):

1. [`q1_array_menu.cpp`](./Lab_Assignment_1_Arrays/q1_array_menu.cpp) — Menu-driven array operations: `CREATE`, `DISPLAY`, `INSERT`, `DELETE`, `LINEAR SEARCH`, `EXIT`.
2. [`q2_remove_duplicates.cpp`](./Lab_Assignment_1_Arrays/q2_remove_duplicates.cpp) — Removes duplicate elements from an array in place.
3. [`q3_rotate_array.cpp`](./Lab_Assignment_1_Arrays/q3_rotate_array.cpp) — Rotates a 1-D array left and right by `K` positions.
4. [`q4_array_and_matrix_ops.cpp`](./Lab_Assignment_1_Arrays/q4_array_and_matrix_ops.cpp) — Reverses an array, multiplies two matrices, and computes matrix transpose.
5. [`q5_row_column_sum.cpp`](./Lab_Assignment_1_Arrays/q5_row_column_sum.cpp) — Computes sum of every row and every column in a 2-D array.

## Lab Assignment 2: Arrays, Strings & Matrices

Located in [`Lab_Assignment_2_Arrays_Strings_Matrices/`](./Lab_Assignment_2_Arrays_Strings_Matrices):

1. [`q1_binary_search.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q1_binary_search.cpp) — Binary Search `O(log n)` compared with Linear Search `O(n)`.
2. [`q2_bubble_sort_fixed.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q2_bubble_sort_fixed.cpp) — Bubble Sort on `{64, 34, 25, 12, 22, 11, 90}`.
3. [`q3_missing_number_sorted.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q3_missing_number_sorted.cpp) — Finds missing number in sorted `1..n` array using linear scan and binary search.
4. [`q4_string_programs.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q4_string_programs.cpp) — Menu-driven string operations: concatenate, reverse, delete vowels, alphabetical sort, uppercase-to-lowercase.
5. [`q5_special_matrices.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q5_special_matrices.cpp) — Space-efficient 1-D storage for Diagonal, Tri-diagonal, Lower Triangular, Upper Triangular, and Symmetric matrices.
6. [`q6_sparse_matrix_triplet.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q6_sparse_matrix_triplet.cpp) — Sparse matrix triplet operations: fast transpose, addition, and multiplication.
7. [`q7_count_inversions.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q7_count_inversions.cpp) — Counts inversions in an array of `n` real numbers using merge sort.
8. [`q8_count_distinct_elements.cpp`](./Lab_Assignment_2_Arrays_Strings_Matrices/q8_count_distinct_elements.cpp) — Counts total distinct elements in an array.

## Lab Assignment 3: Stacks

Located in [`Lab_Assignment_3_Stacks/`](./Lab_Assignment_3_Stacks):

1. [`q1_stack_array_menu.cpp`](./Lab_Assignment_3_Stacks/q1_stack_array_menu.cpp) — Menu-driven array-based stack demonstrating `push()`, `pop()`, `isEmpty()`, `isFull()`, `display()`, and `peek()`.
2. [`q2_reverse_string_stack.cpp`](./Lab_Assignment_3_Stacks/q2_reverse_string_stack.cpp) — Reverses an input string using a stack.
3. [`q3_balanced_parentheses.cpp`](./Lab_Assignment_3_Stacks/q3_balanced_parentheses.cpp) — Checks whether an expression has balanced parentheses (`()`, `{}`, `[]`).
4. [`q4_infix_to_postfix.cpp`](./Lab_Assignment_3_Stacks/q4_infix_to_postfix.cpp) — Converts an infix expression into a postfix expression using operator precedence and associativity.
5. [`q5_postfix_evaluation.cpp`](./Lab_Assignment_3_Stacks/q5_postfix_evaluation.cpp) — Evaluates a postfix expression (supports both compact single-digit expressions and space-separated multi-digit tokens).

## Lab Assignment 4: Queues

Located in [`Lab_Assignment_4_Queues/`](./Lab_Assignment_4_Queues):

1. [`q1_simple_queue_menu.cpp`](./Lab_Assignment_4_Queues/q1_simple_queue_menu.cpp) — Menu-driven array-based simple queue demonstrating `enqueue()`, `dequeue()`, `isEmpty()`, `isFull()`, `display()`, and `peek()`.
2. [`q2_circular_queue_menu.cpp`](./Lab_Assignment_4_Queues/q2_circular_queue_menu.cpp) — Menu-driven circular queue demonstrating `enqueue()`, `dequeue()`, `isEmpty()`, `isFull()`, `display()`, and `peek()`.
3. [`q3_interleave_queue.cpp`](./Lab_Assignment_4_Queues/q3_interleave_queue.cpp) — Interleaves the first half of a queue with its second half.
4. [`q4_first_non_repeating_char.cpp`](./Lab_Assignment_4_Queues/q4_first_non_repeating_char.cpp) — Finds the first non-repeating character at each step in a character stream using a queue.
5. [`q5_stack_using_queues.cpp`](./Lab_Assignment_4_Queues/q5_stack_using_queues.cpp) — Implements a stack using (a) two queues and (b) one queue.

## Lab Assignment 5: Single Linked List

Located in [`Lab_Assignment_5_Singly_Linked_List/`](./Lab_Assignment_5_Singly_Linked_List):

1. [`q1_singly_linked_list_menu.cpp`](./Lab_Assignment_5_Singly_Linked_List/q1_singly_linked_list_menu.cpp) — Menu-driven Singly Linked List supporting insertion (beginning, end, after/before node), deletion (beginning, end, specific node), search, and display.
2. [`q2_count_delete_occurrences.cpp`](./Lab_Assignment_5_Singly_Linked_List/q2_count_delete_occurrences.cpp) — Counts and deletes all occurrences of a given key in a singly linked list.
3. [`q3_middle_of_linked_list.cpp`](./Lab_Assignment_5_Singly_Linked_List/q3_middle_of_linked_list.cpp) — Finds the middle element of a singly linked list using slow/fast pointers.
4. [`q4_reverse_linked_list.cpp`](./Lab_Assignment_5_Singly_Linked_List/q4_reverse_linked_list.cpp) — Reverses a singly linked list iteratively.

## Lab Assignment 6: Doubly and Circular Linked List

Located in [`Lab_Assignment_6_Doubly_Circular_Linked_List/`](./Lab_Assignment_6_Doubly_Circular_Linked_List):

1. [`q1_doubly_circular_menu.cpp`](./Lab_Assignment_6_Doubly_Circular_Linked_List/q1_doubly_circular_menu.cpp) — Menu-driven Doubly Linked List and Circular Linked List supporting first/last/after/before insertion, deletion, and search.
2. [`q2_display_circular_repeat_head.cpp`](./Lab_Assignment_6_Doubly_Circular_Linked_List/q2_display_circular_repeat_head.cpp) — Displays all circular linked list node values, repeating the head value at the end.
3. [`q3_size_doubly_circular.cpp`](./Lab_Assignment_6_Doubly_Circular_Linked_List/q3_size_doubly_circular.cpp) — Finds the size of a Doubly Linked List and a Circular Linked List.
4. [`q4_doubly_palindrome.cpp`](./Lab_Assignment_6_Doubly_Circular_Linked_List/q4_doubly_palindrome.cpp) — Checks whether a doubly linked list of characters is a palindrome.
5. [`q5_check_circular_linked_list.cpp`](./Lab_Assignment_6_Doubly_Circular_Linked_List/q5_check_circular_linked_list.cpp) — Checks whether a linked list is circular.

## Lab Assignment 7: Sorting

Located in [`Lab_Assignment_7_Sorting/`](./Lab_Assignment_7_Sorting):

1. [`q1_sorting_techniques.cpp`](./Lab_Assignment_7_Sorting/q1_sorting_techniques.cpp) — Menu-driven implementation of Selection Sort, Insertion Sort, Bubble Sort, Merge Sort, and Quick Sort.
2. [`q2_bidirectional_selection_sort.cpp`](./Lab_Assignment_7_Sorting/q2_bidirectional_selection_sort.cpp) — Bidirectional selection sort placing both minimum and maximum elements on each pass.

## Lab Assignment 8: Binary Search Trees and Heap

Located in [`Lab_Assignment_8_BST_and_Heap/`](./Lab_Assignment_8_BST_and_Heap):

1. [`q1_binary_tree_traversals.cpp`](./Lab_Assignment_8_BST_and_Heap/q1_binary_tree_traversals.cpp) — Recursive Pre-order, In-order, and Post-order binary tree traversals.
2. [`q2_bst_operations.cpp`](./Lab_Assignment_8_BST_and_Heap/q2_bst_operations.cpp) — BST search (recursive & iterative), maximum/minimum element, and in-order successor/predecessor.
3. [`q3_bst_insert_delete_depths.cpp`](./Lab_Assignment_8_BST_and_Heap/q3_bst_insert_delete_depths.cpp) — BST insertion (no duplicates), deletion, maximum depth, and minimum depth.
4. [`q4_check_is_bst.cpp`](./Lab_Assignment_8_BST_and_Heap/q4_check_is_bst.cpp) — Determines whether a binary tree is a valid BST.
5. [`q5_heapsort.cpp`](./Lab_Assignment_8_BST_and_Heap/q5_heapsort.cpp) — Heapsort in increasing and decreasing order.
6. [`q6_priority_queue_heap.cpp`](./Lab_Assignment_8_BST_and_Heap/q6_priority_queue_heap.cpp) — Priority queue (Max-PQ and Min-PQ) implemented using heaps.

## Lab Assignment 9: Graphs

Located in [`Lab_Assignment_9_Graphs/`](./Lab_Assignment_9_Graphs):

1. [`q1_bfs.cpp`](./Lab_Assignment_9_Graphs/q1_bfs.cpp) — Breadth First Search (BFS) traversal from a starting vertex.
2. [`q2_dfs.cpp`](./Lab_Assignment_9_Graphs/q2_dfs.cpp) — Depth First Search (DFS) traversal from a starting vertex.
3. [`q3_mst_kruskal_prim.cpp`](./Lab_Assignment_9_Graphs/q3_mst_kruskal_prim.cpp) — Minimum Spanning Tree using both Kruskal's (Union-Find) and Prim's (min-heap) algorithms.
4. [`q4_dijkstra.cpp`](./Lab_Assignment_9_Graphs/q4_dijkstra.cpp) — Dijkstra's shortest path algorithm with distance and path reconstruction.

## Lab Assignment 10: Hashing

Located in [`Lab_Assignment_10_Hashing/`](./Lab_Assignment_10_Hashing):

1. [`q1_contains_duplicates.cpp`](./Lab_Assignment_10_Hashing/q1_contains_duplicates.cpp) — Checks if an integer array contains duplicates using a hash set.
2. [`q2_common_elements.cpp`](./Lab_Assignment_10_Hashing/q2_common_elements.cpp) — Finds common elements between two arrays using a hash set.
3. [`q3_frequency_count.cpp`](./Lab_Assignment_10_Hashing/q3_frequency_count.cpp) — Counts the frequency of each element in an array using a hash map.
4. [`q4_first_non_repeating.cpp`](./Lab_Assignment_10_Hashing/q4_first_non_repeating.cpp) — Finds the first non-repeating element in an array using a hash map.
5. [`q5_linked_list_cycle.cpp`](./Lab_Assignment_10_Hashing/q5_linked_list_cycle.cpp) — Detects a loop/cycle in a linked list using a hash set.
6. [`q6_binary_tree_duplicates.cpp`](./Lab_Assignment_10_Hashing/q6_binary_tree_duplicates.cpp) — Checks if a binary tree contains duplicate node values using a hash set.
