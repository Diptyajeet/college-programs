# College Programs

[![Tests](https://github.com/Diptyajeet/college-programs/actions/workflows/tests.yml/badge.svg)](https://github.com/Diptyajeet/college-programs/actions/workflows/tests.yml)

B.Tech CSE programs for the MAKAUT syllabus, year by year, in **C**, **C++** and **Python**.

The same program has the same number and name in all three languages, so they are easy to compare.

## Practice website

**[Open the practice website](https://diptyajeet.github.io/college-programs/)**: read any program, write it yourself beside it, run it, and get marks out of 100 with remarks. It is made from the files in this repo ([how it works](website)).

## Folders

```
C/        CPP/        Python/        <- pick a language
  1st-Year/
  2nd-Year/
    Basic-DSA/
    Advanced-DSA/
  3rd-Year/
  4th-Year/
  Extra/                 <- not in the syllabus, but good to know
    Language-Skills/
    Interview-DSA/
tests/                   <- checks every program
website/                 <- the practice website
```

**Go to:** [1st Year](#1st-year) · [Basic DSA](#basic-dsa) · [Advanced DSA](#advanced-dsa) · [3rd Year](#3rd-year) · [4th Year](#4th-year) · [Extra: Language Skills](#language-skills) · [Extra: Interview DSA](#interview-dsa)

## Inside every file

1. **Top:** what the program does, the main idea and the time complexity
2. **Middle:** the code, with simple comments
3. **Bottom:** the real output

## How to run

Open a terminal in the folder of the program.

| Language | Command (Windows PowerShell) |
|---|---|
| C | `gcc -std=c99 03_stack.c -o app -lm; ./app` |
| C++ | `g++ -std=c++11 03_stack.cpp -o app; ./app` |
| Python | `python 03_stack.py` |

On Linux or Mac, use `python3` instead of `python`.

## Tests

```
python tests/run_tests.py
```

This compiles every C and C++ program with warnings on, runs all programs in the three languages, and compares the result with the output written in each file. It also runs [edge case tests](tests/edge_cases): empty lists, single elements, duplicates and more.

GitHub Actions runs the same checks on every push to `main` and every pull request, and also looks for memory errors and leaks with `--sanitize`.

<a id="1st-year"></a>

## 1st Year: Programming Basics

Semester 2, Programming for Problem Solving (ES-CS291)

| No. | Program | C | C++ | Python |
|---|---|---|---|---|
| 01 | First steps: print, expressions, remainder | [C](C/1st-Year/01_basics.c) | [C++](CPP/1st-Year/01_basics.cpp) | [Python](Python/1st-Year/01_basics.py) |
| 02 | Area of rectangle and circle, volume of cylinder | [C](C/1st-Year/02_area_and_volume.c) | [C++](CPP/1st-Year/02_area_and_volume.cpp) | [Python](Python/1st-Year/02_area_and_volume.py) |
| 03 | Simple interest | [C](C/1st-Year/03_simple_interest.c) | [C++](CPP/1st-Year/03_simple_interest.cpp) | [Python](Python/1st-Year/03_simple_interest.py) |
| 04 | Celsius to Fahrenheit | [C](C/1st-Year/04_celsius_to_fahrenheit.c) | [C++](CPP/1st-Year/04_celsius_to_fahrenheit.cpp) | [Python](Python/1st-Year/04_celsius_to_fahrenheit.py) |
| 05 | Pass or fail, and grade | [C](C/1st-Year/05_pass_fail_and_grade.c) | [C++](CPP/1st-Year/05_pass_fail_and_grade.cpp) | [Python](Python/1st-Year/05_pass_fail_and_grade.py) |
| 06 | Income tax using slabs | [C](C/1st-Year/06_income_tax.c) | [C++](CPP/1st-Year/06_income_tax.cpp) | [Python](Python/1st-Year/06_income_tax.py) |
| 07 | Leap year check | [C](C/1st-Year/07_leap_year.c) | [C++](CPP/1st-Year/07_leap_year.cpp) | [Python](Python/1st-Year/07_leap_year.py) |
| 08 | Uppercase, lowercase or neither | [C](C/1st-Year/08_character_case.c) | [C++](CPP/1st-Year/08_character_case.cpp) | [Python](Python/1st-Year/08_character_case.py) |
| 09 | Greatest of four numbers | [C](C/1st-Year/09_greatest_of_four.c) | [C++](CPP/1st-Year/09_greatest_of_four.cpp) | [Python](Python/1st-Year/09_greatest_of_four.py) |
| 10 | Multiplication table: forward, reverse and sum | [C](C/1st-Year/10_multiplication_table.c) | [C++](CPP/1st-Year/10_multiplication_table.cpp) | [Python](Python/1st-Year/10_multiplication_table.py) |
| 11 | Sum and factorial using three kinds of loops | [C](C/1st-Year/11_sum_and_factorial.c) | [C++](CPP/1st-Year/11_sum_and_factorial.cpp) | [Python](Python/1st-Year/11_sum_and_factorial.py) |
| 12 | Prime number check | [C](C/1st-Year/12_prime_check.c) | [C++](CPP/1st-Year/12_prime_check.cpp) | [Python](Python/1st-Year/12_prime_check.py) |
| 13 | Star patterns | [C](C/1st-Year/13_star_patterns.c) | [C++](CPP/1st-Year/13_star_patterns.cpp) | [Python](Python/1st-Year/13_star_patterns.py) |
| 14 | Functions and recursion | [C](C/1st-Year/14_functions_and_recursion.c) | [C++](CPP/1st-Year/14_functions_and_recursion.cpp) | [Python](Python/1st-Year/14_functions_and_recursion.py) |
| 15 | Pointers and passing values to functions | [C](C/1st-Year/15_pointers.c) | [C++](CPP/1st-Year/15_pointers.cpp) | [Python](Python/1st-Year/15_pointers.py) |
| 16 | Arrays: sum, largest, search and bubble sort | [C](C/1st-Year/16_arrays.c) | [C++](CPP/1st-Year/16_arrays.cpp) | [Python](Python/1st-Year/16_arrays.py) |
| 17 | Matrix addition, multiplication and transpose | [C](C/1st-Year/17_matrix.c) | [C++](CPP/1st-Year/17_matrix.cpp) | [Python](Python/1st-Year/17_matrix.py) |
| 18 | String length, reverse, palindrome and vowels | [C](C/1st-Year/18_strings.c) | [C++](CPP/1st-Year/18_strings.cpp) | [Python](Python/1st-Year/18_strings.py) |
| 19 | Root finding, differentiation and integration | [C](C/1st-Year/19_numerical_methods.c) | [C++](CPP/1st-Year/19_numerical_methods.cpp) | [Python](Python/1st-Year/19_numerical_methods.py) |
| 20 | Student records | [C](C/1st-Year/20_structures.c) | [C++](CPP/1st-Year/20_structures.cpp) | [Python](Python/1st-Year/20_structures.py) |
| 21 | Write to a file and read it back | [C](C/1st-Year/21_file_handling.c) | [C++](CPP/1st-Year/21_file_handling.cpp) | [Python](Python/1st-Year/21_file_handling.py) |

<a id="basic-dsa"></a>

## 2nd Year: Basic DSA

Semester 3, Data Structure & Algorithms (PCC-CS391)

| No. | Program | C | C++ | Python |
|---|---|---|---|---|
| 01 | Array insert, delete and traverse | [C](C/2nd-Year/Basic-DSA/01_array_operations.c) | [C++](CPP/2nd-Year/Basic-DSA/01_array_operations.cpp) | [Python](Python/2nd-Year/Basic-DSA/01_array_operations.py) |
| 02 | Linear search and binary search | [C](C/2nd-Year/Basic-DSA/02_searching.c) | [C++](CPP/2nd-Year/Basic-DSA/02_searching.cpp) | [Python](Python/2nd-Year/Basic-DSA/02_searching.py) |
| 03 | Stack using an array | [C](C/2nd-Year/Basic-DSA/03_stack.c) | [C++](CPP/2nd-Year/Basic-DSA/03_stack.cpp) | [Python](Python/2nd-Year/Basic-DSA/03_stack.py) |
| 04 | Circular queue using an array | [C](C/2nd-Year/Basic-DSA/04_circular_queue.c) | [C++](CPP/2nd-Year/Basic-DSA/04_circular_queue.cpp) | [Python](Python/2nd-Year/Basic-DSA/04_circular_queue.py) |
| 05 | Infix to postfix, then evaluate | [C](C/2nd-Year/Basic-DSA/05_infix_to_postfix.c) | [C++](CPP/2nd-Year/Basic-DSA/05_infix_to_postfix.cpp) | [Python](Python/2nd-Year/Basic-DSA/05_infix_to_postfix.py) |
| 06 | Singly linked list: insert, delete, reverse | [C](C/2nd-Year/Basic-DSA/06_linked_list.c) | [C++](CPP/2nd-Year/Basic-DSA/06_linked_list.cpp) | [Python](Python/2nd-Year/Basic-DSA/06_linked_list.py) |
| 07 | Doubly linked list | [C](C/2nd-Year/Basic-DSA/07_doubly_linked_list.c) | [C++](CPP/2nd-Year/Basic-DSA/07_doubly_linked_list.cpp) | [Python](Python/2nd-Year/Basic-DSA/07_doubly_linked_list.py) |
| 08 | Circular linked list | [C](C/2nd-Year/Basic-DSA/08_circular_linked_list.c) | [C++](CPP/2nd-Year/Basic-DSA/08_circular_linked_list.cpp) | [Python](Python/2nd-Year/Basic-DSA/08_circular_linked_list.py) |
| 09 | Stack and queue using linked lists | [C](C/2nd-Year/Basic-DSA/09_linked_stack_queue.c) | [C++](CPP/2nd-Year/Basic-DSA/09_linked_stack_queue.cpp) | [Python](Python/2nd-Year/Basic-DSA/09_linked_stack_queue.py) |
| 10 | Polynomial addition and multiplication | [C](C/2nd-Year/Basic-DSA/10_polynomial.c) | [C++](CPP/2nd-Year/Basic-DSA/10_polynomial.cpp) | [Python](Python/2nd-Year/Basic-DSA/10_polynomial.py) |
| 11 | Bubble, selection and insertion sort | [C](C/2nd-Year/Basic-DSA/11_simple_sorting.c) | [C++](CPP/2nd-Year/Basic-DSA/11_simple_sorting.cpp) | [Python](Python/2nd-Year/Basic-DSA/11_simple_sorting.py) |
| 12 | Tree traversal: recursive and non-recursive | [C](C/2nd-Year/Basic-DSA/12_binary_tree_traversal.c) | [C++](CPP/2nd-Year/Basic-DSA/12_binary_tree_traversal.cpp) | [Python](Python/2nd-Year/Basic-DSA/12_binary_tree_traversal.py) |
| 13 | Binary search tree: insert, search, delete | [C](C/2nd-Year/Basic-DSA/13_binary_search_tree.c) | [C++](CPP/2nd-Year/Basic-DSA/13_binary_search_tree.cpp) | [Python](Python/2nd-Year/Basic-DSA/13_binary_search_tree.py) |
| 14 | Hash table with linear probing | [C](C/2nd-Year/Basic-DSA/14_hash_table.c) | [C++](CPP/2nd-Year/Basic-DSA/14_hash_table.cpp) | [Python](Python/2nd-Year/Basic-DSA/14_hash_table.py) |

<a id="advanced-dsa"></a>

## 2nd Year: Advanced DSA

Semester 3 and 4, mainly Design & Analysis of Algorithms (PCC-CS494)

| No. | Program | C | C++ | Python |
|---|---|---|---|---|
| 01 | Merge sort | [C](C/2nd-Year/Advanced-DSA/01_merge_sort.c) | [C++](CPP/2nd-Year/Advanced-DSA/01_merge_sort.cpp) | [Python](Python/2nd-Year/Advanced-DSA/01_merge_sort.py) |
| 02 | Quick sort | [C](C/2nd-Year/Advanced-DSA/02_quick_sort.c) | [C++](CPP/2nd-Year/Advanced-DSA/02_quick_sort.cpp) | [Python](Python/2nd-Year/Advanced-DSA/02_quick_sort.py) |
| 03 | Heap sort | [C](C/2nd-Year/Advanced-DSA/03_heap_sort.c) | [C++](CPP/2nd-Year/Advanced-DSA/03_heap_sort.cpp) | [Python](Python/2nd-Year/Advanced-DSA/03_heap_sort.py) |
| 04 | Minimum and maximum by divide and conquer | [C](C/2nd-Year/Advanced-DSA/04_min_max.c) | [C++](CPP/2nd-Year/Advanced-DSA/04_min_max.cpp) | [Python](Python/2nd-Year/Advanced-DSA/04_min_max.py) |
| 05 | AVL tree (self-balancing BST) | [C](C/2nd-Year/Advanced-DSA/05_avl_tree.c) | [C++](CPP/2nd-Year/Advanced-DSA/05_avl_tree.cpp) | [Python](Python/2nd-Year/Advanced-DSA/05_avl_tree.py) |
| 06 | Threaded binary tree | [C](C/2nd-Year/Advanced-DSA/06_threaded_binary_tree.c) | [C++](CPP/2nd-Year/Advanced-DSA/06_threaded_binary_tree.cpp) | [Python](Python/2nd-Year/Advanced-DSA/06_threaded_binary_tree.py) |
| 07 | Graph traversal: BFS and DFS | [C](C/2nd-Year/Advanced-DSA/07_bfs_dfs.c) | [C++](CPP/2nd-Year/Advanced-DSA/07_bfs_dfs.cpp) | [Python](Python/2nd-Year/Advanced-DSA/07_bfs_dfs.py) |
| 08 | Dijkstra shortest path | [C](C/2nd-Year/Advanced-DSA/08_dijkstra.c) | [C++](CPP/2nd-Year/Advanced-DSA/08_dijkstra.cpp) | [Python](Python/2nd-Year/Advanced-DSA/08_dijkstra.py) |
| 09 | Bellman-Ford shortest path | [C](C/2nd-Year/Advanced-DSA/09_bellman_ford.c) | [C++](CPP/2nd-Year/Advanced-DSA/09_bellman_ford.cpp) | [Python](Python/2nd-Year/Advanced-DSA/09_bellman_ford.py) |
| 10 | Floyd-Warshall all-pairs shortest path | [C](C/2nd-Year/Advanced-DSA/10_floyd_warshall.c) | [C++](CPP/2nd-Year/Advanced-DSA/10_floyd_warshall.cpp) | [Python](Python/2nd-Year/Advanced-DSA/10_floyd_warshall.py) |
| 11 | Minimum spanning tree: Prim and Kruskal | [C](C/2nd-Year/Advanced-DSA/11_minimum_spanning_tree.c) | [C++](CPP/2nd-Year/Advanced-DSA/11_minimum_spanning_tree.cpp) | [Python](Python/2nd-Year/Advanced-DSA/11_minimum_spanning_tree.py) |
| 12 | Knapsack: fractional (greedy) and 0/1 (DP) | [C](C/2nd-Year/Advanced-DSA/12_knapsack.c) | [C++](CPP/2nd-Year/Advanced-DSA/12_knapsack.cpp) | [Python](Python/2nd-Year/Advanced-DSA/12_knapsack.py) |
| 13 | Job sequencing with deadlines | [C](C/2nd-Year/Advanced-DSA/13_job_sequencing.c) | [C++](CPP/2nd-Year/Advanced-DSA/13_job_sequencing.cpp) | [Python](Python/2nd-Year/Advanced-DSA/13_job_sequencing.py) |
| 14 | Matrix chain multiplication | [C](C/2nd-Year/Advanced-DSA/14_matrix_chain.c) | [C++](CPP/2nd-Year/Advanced-DSA/14_matrix_chain.cpp) | [Python](Python/2nd-Year/Advanced-DSA/14_matrix_chain.py) |
| 15 | Travelling salesman problem | [C](C/2nd-Year/Advanced-DSA/15_travelling_salesman.c) | [C++](CPP/2nd-Year/Advanced-DSA/15_travelling_salesman.cpp) | [Python](Python/2nd-Year/Advanced-DSA/15_travelling_salesman.py) |
| 16 | 8 Queens problem (backtracking) | [C](C/2nd-Year/Advanced-DSA/16_n_queens.c) | [C++](CPP/2nd-Year/Advanced-DSA/16_n_queens.cpp) | [Python](Python/2nd-Year/Advanced-DSA/16_n_queens.py) |
| 17 | Graph coloring (backtracking) | [C](C/2nd-Year/Advanced-DSA/17_graph_coloring.c) | [C++](CPP/2nd-Year/Advanced-DSA/17_graph_coloring.cpp) | [Python](Python/2nd-Year/Advanced-DSA/17_graph_coloring.py) |
| 18 | Hamiltonian cycle (backtracking) | [C](C/2nd-Year/Advanced-DSA/18_hamiltonian_cycle.c) | [C++](CPP/2nd-Year/Advanced-DSA/18_hamiltonian_cycle.cpp) | [Python](Python/2nd-Year/Advanced-DSA/18_hamiltonian_cycle.py) |
| 19 | 15 puzzle (branch and bound) | [C](C/2nd-Year/Advanced-DSA/19_fifteen_puzzle.c) | [C++](CPP/2nd-Year/Advanced-DSA/19_fifteen_puzzle.cpp) | [Python](Python/2nd-Year/Advanced-DSA/19_fifteen_puzzle.py) |
| 20 | Topological sort (Kahn) | [C](C/2nd-Year/Advanced-DSA/20_topological_sort.c) | [C++](CPP/2nd-Year/Advanced-DSA/20_topological_sort.cpp) | [Python](Python/2nd-Year/Advanced-DSA/20_topological_sort.py) |

<a id="3rd-year"></a>

## 3rd Year: OS, Networks, Compiler, OOP, DBMS

Semester 5 and 6 (PCC-CS501, CS592, CS593, CS691, CS692)

| No. | Program | C | C++ | Python |
|---|---|---|---|---|
| 01 | OS: FCFS and SJF scheduling | [C](C/3rd-Year/01_cpu_scheduling.c) | [C++](CPP/3rd-Year/01_cpu_scheduling.cpp) | [Python](Python/3rd-Year/01_cpu_scheduling.py) |
| 02 | OS: Round Robin scheduling | [C](C/3rd-Year/02_round_robin.c) | [C++](CPP/3rd-Year/02_round_robin.cpp) | [Python](Python/3rd-Year/02_round_robin.py) |
| 03 | OS: Banker's algorithm (deadlock avoidance) | [C](C/3rd-Year/03_bankers_algorithm.c) | [C++](CPP/3rd-Year/03_bankers_algorithm.cpp) | [Python](Python/3rd-Year/03_bankers_algorithm.py) |
| 04 | OS: FIFO and LRU page replacement | [C](C/3rd-Year/04_page_replacement.c) | [C++](CPP/3rd-Year/04_page_replacement.cpp) | [Python](Python/3rd-Year/04_page_replacement.py) |
| 05 | Compiler: simple lexical analyzer | [C](C/3rd-Year/05_lexical_analyzer.c) | [C++](CPP/3rd-Year/05_lexical_analyzer.cpp) | [Python](Python/3rd-Year/05_lexical_analyzer.py) |
| 06 | Networks: CRC error detection | [C](C/3rd-Year/06_crc.c) | [C++](CPP/3rd-Year/06_crc.cpp) | [Python](Python/3rd-Year/06_crc.py) |
| 07 | Networks: Go-Back-N sliding window | [C](C/3rd-Year/07_sliding_window.c) | [C++](CPP/3rd-Year/07_sliding_window.cpp) | [Python](Python/3rd-Year/07_sliding_window.py) |
| 08 | Networks: subnet calculator | [C](C/3rd-Year/08_subnet_calculator.c) | [C++](CPP/3rd-Year/08_subnet_calculator.cpp) | [Python](Python/3rd-Year/08_subnet_calculator.py) |
| 09 | OOP: class, constructor, inheritance, overriding | - | [C++](CPP/3rd-Year/09_oop.cpp) | [Python](Python/3rd-Year/09_oop.py) |
| 10 | DBMS: SQL with SQLite | - | - | [Python](Python/3rd-Year/10_sql_database.py) |
| 11 | Networks: TCP client and multithreaded server | - | - | [Python](Python/3rd-Year/11_tcp_socket.py) |
| 12 | OS: producer-consumer with threads and semaphores | - | - | [Python](Python/3rd-Year/12_threads_and_semaphore.py) |
| 13 | OS: Priority scheduling | [C](C/3rd-Year/13_priority_scheduling.c) | [C++](CPP/3rd-Year/13_priority_scheduling.cpp) | [Python](Python/3rd-Year/13_priority_scheduling.py) |
| 14 | OS: SRTF (preemptive SJF) scheduling | [C](C/3rd-Year/14_srtf_scheduling.c) | [C++](CPP/3rd-Year/14_srtf_scheduling.cpp) | [Python](Python/3rd-Year/14_srtf_scheduling.py) |
| 15 | OS: Optimal page replacement | [C](C/3rd-Year/15_optimal_page_replacement.c) | [C++](CPP/3rd-Year/15_optimal_page_replacement.cpp) | [Python](Python/3rd-Year/15_optimal_page_replacement.py) |
| 16 | DBMS: Transactions (COMMIT and ROLLBACK) | - | - | [Python](Python/3rd-Year/16_transactions.py) |
| 17 | DBMS: Normalisation (1NF, 2NF, 3NF) | - | - | [Python](Python/3rd-Year/17_normalisation.py) |

<a id="4th-year"></a>

## 4th Year: Machine Learning, Cryptography, NLP

Semester 7 and 8 electives (PEC-CS701E, PEC-CS702A, PEC-CS801B, PEC-CS801C)

| No. | Program | C | C++ | Python |
|---|---|---|---|---|
| 01 | Cryptography: substitution and transposition | [C](C/4th-Year/01_caesar_and_rail_fence.c) | [C++](CPP/4th-Year/01_caesar_and_rail_fence.cpp) | [Python](Python/4th-Year/01_caesar_and_rail_fence.py) |
| 02 | Cryptography: RSA | [C](C/4th-Year/02_rsa.c) | [C++](CPP/4th-Year/02_rsa.cpp) | [Python](Python/4th-Year/02_rsa.py) |
| 03 | ML: linear regression | [C](C/4th-Year/03_linear_regression.c) | [C++](CPP/4th-Year/03_linear_regression.cpp) | [Python](Python/4th-Year/03_linear_regression.py) |
| 04 | ML: K-nearest neighbours | [C](C/4th-Year/04_knn.c) | [C++](CPP/4th-Year/04_knn.cpp) | [Python](Python/4th-Year/04_knn.py) |
| 05 | ML: K-means clustering | [C](C/4th-Year/05_kmeans.c) | [C++](CPP/4th-Year/05_kmeans.cpp) | [Python](Python/4th-Year/05_kmeans.py) |
| 06 | Neural network: perceptron learns the AND gate | [C](C/4th-Year/06_perceptron.c) | [C++](CPP/4th-Year/06_perceptron.cpp) | [Python](Python/4th-Year/06_perceptron.py) |
| 07 | NLP: minimum edit distance (spell checking) | [C](C/4th-Year/07_edit_distance.c) | [C++](CPP/4th-Year/07_edit_distance.cpp) | [Python](Python/4th-Year/07_edit_distance.py) |

<a id="language-skills"></a>

## Extra: Language Skills

Not in the MAKAUT syllabus. These topics are different for each language, because each language has its own strengths.

### C

| No. | Topic | Code |
|---|---|---|
| 01 | Dynamic memory: malloc, realloc, free | [Open](C/Extra/Language-Skills/01_dynamic_memory.c) |
| 02 | Bit manipulation | [Open](C/Extra/Language-Skills/02_bit_manipulation.c) |
| 03 | Function pointers and qsort | [Open](C/Extra/Language-Skills/03_function_pointers.c) |
| 04 | Command line arguments | [Open](C/Extra/Language-Skills/04_command_line.c) |
| 05 | Macros and the preprocessor | [Open](C/Extra/Language-Skills/05_macros.c) |
| 06 | enum, union and typedef | [Open](C/Extra/Language-Skills/06_enum_union_typedef.c) |
| 07 | Scope and static variables | [Open](C/Extra/Language-Skills/07_static_and_scope.c) |
| 08 | Binary files: fwrite, fread, fseek | [Open](C/Extra/Language-Skills/08_binary_files.c) |
| 09 | Safe input and error checking | [Open](C/Extra/Language-Skills/09_safe_input.c) |
| 10 | Common mistakes in C | [Open](C/Extra/Language-Skills/10_common_mistakes.c) |

### C++

| No. | Topic | Code |
|---|---|---|
| 01 | STL containers: vector, map, set and more | [Open](CPP/Extra/Language-Skills/01_stl_containers.cpp) |
| 02 | STL algorithms and lambda functions | [Open](CPP/Extra/Language-Skills/02_stl_algorithms.cpp) |
| 03 | Smart pointers and RAII | [Open](CPP/Extra/Language-Skills/03_smart_pointers.cpp) |
| 04 | Copy and move | [Open](CPP/Extra/Language-Skills/04_move_semantics.cpp) |
| 05 | Exception handling | [Open](CPP/Extra/Language-Skills/05_exceptions.cpp) |
| 06 | Class templates | [Open](CPP/Extra/Language-Skills/06_class_templates.cpp) |
| 07 | String streams | [Open](CPP/Extra/Language-Skills/07_string_streams.cpp) |
| 08 | Diamond problem and virtual inheritance | [Open](CPP/Extra/Language-Skills/08_diamond_problem.cpp) |
| 09 | Common mistakes in C++ | [Open](CPP/Extra/Language-Skills/09_common_mistakes.cpp) |

### Python

| No. | Topic | Code |
|---|---|---|
| 01 | List, tuple, set and dictionary | [Open](Python/Extra/Language-Skills/01_collections.py) |
| 02 | Slicing and comprehensions | [Open](Python/Extra/Language-Skills/02_comprehensions.py) |
| 03 | \*args, \*\*kwargs and lambda | [Open](Python/Extra/Language-Skills/03_args_and_lambda.py) |
| 04 | Generators and yield | [Open](Python/Extra/Language-Skills/04_generators.py) |
| 05 | Decorators | [Open](Python/Extra/Language-Skills/05_decorators.py) |
| 06 | Exception handling | [Open](Python/Extra/Language-Skills/06_exceptions.py) |
| 07 | Dataclasses and type hints | [Open](Python/Extra/Language-Skills/07_dataclasses.py) |
| 08 | Useful modules: Counter, defaultdict, itertools | [Open](Python/Extra/Language-Skills/08_useful_modules.py) |
| 09 | JSON and CSV files | [Open](Python/Extra/Language-Skills/09_json_and_csv.py) |
| 10 | Unit testing | [Open](Python/Extra/Language-Skills/10_unit_testing.py) |
| 11 | Common mistakes in Python | [Open](Python/Extra/Language-Skills/11_common_mistakes.py) |

<a id="interview-dsa"></a>

## Extra: Interview DSA

Not in the MAKAUT syllabus as lab programs. These problem-solving patterns are common in placement tests and interviews.

### Basic

| No. | Program | C | C++ | Python | LeetCode practice |
|---|---|---|---|---|---|
| 01 | Two pointers: pair with a given sum | [C](C/Extra/Interview-DSA/01_two_pointers.c) | [C++](CPP/Extra/Interview-DSA/01_two_pointers.cpp) | [Python](Python/Extra/Interview-DSA/01_two_pointers.py) | [167](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/) |
| 02 | Sliding window: longest substring without repeating letters | [C](C/Extra/Interview-DSA/02_longest_substring.c) | [C++](CPP/Extra/Interview-DSA/02_longest_substring.cpp) | [Python](Python/Extra/Interview-DSA/02_longest_substring.py) | [3](https://leetcode.com/problems/longest-substring-without-repeating-characters/) |
| 03 | Prefix sum: fast range sum | [C](C/Extra/Interview-DSA/03_prefix_sum.c) | [C++](CPP/Extra/Interview-DSA/03_prefix_sum.cpp) | [Python](Python/Extra/Interview-DSA/03_prefix_sum.py) | [303](https://leetcode.com/problems/range-sum-query-immutable/) |
| 04 | Maximum subarray sum (Kadane) | [C](C/Extra/Interview-DSA/04_kadane.c) | [C++](CPP/Extra/Interview-DSA/04_kadane.cpp) | [Python](Python/Extra/Interview-DSA/04_kadane.py) | [53](https://leetcode.com/problems/maximum-subarray/) |
| 05 | First and last position using binary search | [C](C/Extra/Interview-DSA/05_first_and_last.c) | [C++](CPP/Extra/Interview-DSA/05_first_and_last.cpp) | [Python](Python/Extra/Interview-DSA/05_first_and_last.py) | [34](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/) |
| 06 | Valid brackets using a stack | [C](C/Extra/Interview-DSA/06_valid_brackets.c) | [C++](CPP/Extra/Interview-DSA/06_valid_brackets.cpp) | [Python](Python/Extra/Interview-DSA/06_valid_brackets.py) | [20](https://leetcode.com/problems/valid-parentheses/) |
| 07 | Next greater element using a stack | [C](C/Extra/Interview-DSA/07_next_greater.c) | [C++](CPP/Extra/Interview-DSA/07_next_greater.cpp) | [Python](Python/Extra/Interview-DSA/07_next_greater.py) | [496](https://leetcode.com/problems/next-greater-element-i/) |
| 08 | Detect a cycle in a linked list (Floyd) | [C](C/Extra/Interview-DSA/08_list_cycle.c) | [C++](CPP/Extra/Interview-DSA/08_list_cycle.cpp) | [Python](Python/Extra/Interview-DSA/08_list_cycle.py) | [142](https://leetcode.com/problems/linked-list-cycle-ii/) |
| 16 | Two sum using a hash table | [C](C/Extra/Interview-DSA/16_two_sum.c) | [C++](CPP/Extra/Interview-DSA/16_two_sum.cpp) | [Python](Python/Extra/Interview-DSA/16_two_sum.py) | [1](https://leetcode.com/problems/two-sum/) |
| 17 | Check if two words are anagrams | [C](C/Extra/Interview-DSA/17_anagram.c) | [C++](CPP/Extra/Interview-DSA/17_anagram.cpp) | [Python](Python/Extra/Interview-DSA/17_anagram.py) | [242](https://leetcode.com/problems/valid-anagram/) |
| 18 | Majority element (Boyer-Moore voting) | [C](C/Extra/Interview-DSA/18_majority_element.c) | [C++](CPP/Extra/Interview-DSA/18_majority_element.cpp) | [Python](Python/Extra/Interview-DSA/18_majority_element.py) | [169](https://leetcode.com/problems/majority-element/) |
| 19 | Rotate an array to the right by k | [C](C/Extra/Interview-DSA/19_rotate_array.c) | [C++](CPP/Extra/Interview-DSA/19_rotate_array.cpp) | [Python](Python/Extra/Interview-DSA/19_rotate_array.py) | [189](https://leetcode.com/problems/rotate-array/) |
| 20 | Best time to buy and sell a stock | [C](C/Extra/Interview-DSA/20_stock_profit.c) | [C++](CPP/Extra/Interview-DSA/20_stock_profit.cpp) | [Python](Python/Extra/Interview-DSA/20_stock_profit.py) | [121](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) |
| 21 | Merge two sorted linked lists | [C](C/Extra/Interview-DSA/21_merge_sorted_lists.c) | [C++](CPP/Extra/Interview-DSA/21_merge_sorted_lists.cpp) | [Python](Python/Extra/Interview-DSA/21_merge_sorted_lists.py) | [21](https://leetcode.com/problems/merge-two-sorted-lists/) |
| 22 | Middle and k-th node from the end of a linked list | [C](C/Extra/Interview-DSA/22_middle_of_list.c) | [C++](CPP/Extra/Interview-DSA/22_middle_of_list.cpp) | [Python](Python/Extra/Interview-DSA/22_middle_of_list.py) | [876](https://leetcode.com/problems/middle-of-the-linked-list/) |
| 23 | Stack that also gives the minimum | [C](C/Extra/Interview-DSA/23_min_stack.c) | [C++](CPP/Extra/Interview-DSA/23_min_stack.cpp) | [Python](Python/Extra/Interview-DSA/23_min_stack.py) | [155](https://leetcode.com/problems/min-stack/) |
| 24 | Height and diameter of a binary tree | [C](C/Extra/Interview-DSA/24_tree_diameter.c) | [C++](CPP/Extra/Interview-DSA/24_tree_diameter.cpp) | [Python](Python/Extra/Interview-DSA/24_tree_diameter.py) | [543](https://leetcode.com/problems/diameter-of-binary-tree/) |
| 25 | House robber: biggest sum without neighbours (DP) | [C](C/Extra/Interview-DSA/25_house_robber.c) | [C++](CPP/Extra/Interview-DSA/25_house_robber.cpp) | [Python](Python/Extra/Interview-DSA/25_house_robber.py) | [198](https://leetcode.com/problems/house-robber/) |

### Advanced

| No. | Program | C | C++ | Python | LeetCode practice |
|---|---|---|---|---|---|
| 09 | Subsets and permutations (recursion) | [C](C/Extra/Interview-DSA/09_subsets_permutations.c) | [C++](CPP/Extra/Interview-DSA/09_subsets_permutations.cpp) | [Python](Python/Extra/Interview-DSA/09_subsets_permutations.py) | [78](https://leetcode.com/problems/subsets/), [46](https://leetcode.com/problems/permutations/) |
| 10 | Coin change: fewest coins (DP) | [C](C/Extra/Interview-DSA/10_coin_change.c) | [C++](CPP/Extra/Interview-DSA/10_coin_change.cpp) | [Python](Python/Extra/Interview-DSA/10_coin_change.py) | [322](https://leetcode.com/problems/coin-change/) |
| 11 | Longest common subsequence (DP) | [C](C/Extra/Interview-DSA/11_common_subsequence.c) | [C++](CPP/Extra/Interview-DSA/11_common_subsequence.cpp) | [Python](Python/Extra/Interview-DSA/11_common_subsequence.py) | [1143](https://leetcode.com/problems/longest-common-subsequence/) |
| 12 | Trie (prefix tree) | [C](C/Extra/Interview-DSA/12_trie.c) | [C++](CPP/Extra/Interview-DSA/12_trie.cpp) | [Python](Python/Extra/Interview-DSA/12_trie.py) | [208](https://leetcode.com/problems/implement-trie-prefix-tree/) |
| 13 | Number of islands (DFS on a grid) | [C](C/Extra/Interview-DSA/13_number_of_islands.c) | [C++](CPP/Extra/Interview-DSA/13_number_of_islands.cpp) | [Python](Python/Extra/Interview-DSA/13_number_of_islands.py) | [200](https://leetcode.com/problems/number-of-islands/) |
| 14 | KMP string matching | [C](C/Extra/Interview-DSA/14_kmp.c) | [C++](CPP/Extra/Interview-DSA/14_kmp.cpp) | [Python](Python/Extra/Interview-DSA/14_kmp.py) | [28](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) |
| 15 | Union-Find (disjoint sets) | [C](C/Extra/Interview-DSA/15_union_find.c) | [C++](CPP/Extra/Interview-DSA/15_union_find.cpp) | [Python](Python/Extra/Interview-DSA/15_union_find.py) | [547](https://leetcode.com/problems/number-of-provinces/) |
| 26 | Merge overlapping intervals | [C](C/Extra/Interview-DSA/26_merge_intervals.c) | [C++](CPP/Extra/Interview-DSA/26_merge_intervals.cpp) | [Python](Python/Extra/Interview-DSA/26_merge_intervals.py) | [56](https://leetcode.com/problems/merge-intervals/) |
| 27 | Binary search in a rotated sorted array | [C](C/Extra/Interview-DSA/27_rotated_search.c) | [C++](CPP/Extra/Interview-DSA/27_rotated_search.cpp) | [Python](Python/Extra/Interview-DSA/27_rotated_search.py) | [33](https://leetcode.com/problems/search-in-rotated-sorted-array/) |
| 28 | Maximum of every window using a deque | [C](C/Extra/Interview-DSA/28_sliding_window_maximum.c) | [C++](CPP/Extra/Interview-DSA/28_sliding_window_maximum.cpp) | [Python](Python/Extra/Interview-DSA/28_sliding_window_maximum.py) | [239](https://leetcode.com/problems/sliding-window-maximum/) |
| 29 | K-th largest element using a heap | [C](C/Extra/Interview-DSA/29_kth_largest.c) | [C++](CPP/Extra/Interview-DSA/29_kth_largest.cpp) | [Python](Python/Extra/Interview-DSA/29_kth_largest.py) | [215](https://leetcode.com/problems/kth-largest-element-in-an-array/) |
| 30 | Largest rectangle in a histogram using a stack | [C](C/Extra/Interview-DSA/30_largest_rectangle.c) | [C++](CPP/Extra/Interview-DSA/30_largest_rectangle.cpp) | [Python](Python/Extra/Interview-DSA/30_largest_rectangle.py) | [84](https://leetcode.com/problems/largest-rectangle-in-histogram/) |
| 31 | Trapping rain water using two pointers | [C](C/Extra/Interview-DSA/31_trapping_rain_water.c) | [C++](CPP/Extra/Interview-DSA/31_trapping_rain_water.cpp) | [Python](Python/Extra/Interview-DSA/31_trapping_rain_water.py) | [42](https://leetcode.com/problems/trapping-rain-water/) |
| 32 | Lowest common ancestor in a binary tree | [C](C/Extra/Interview-DSA/32_lowest_common_ancestor.c) | [C++](CPP/Extra/Interview-DSA/32_lowest_common_ancestor.cpp) | [Python](Python/Extra/Interview-DSA/32_lowest_common_ancestor.py) | [236](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/) |
| 33 | Longest increasing subsequence using binary search | [C](C/Extra/Interview-DSA/33_increasing_subsequence.c) | [C++](CPP/Extra/Interview-DSA/33_increasing_subsequence.cpp) | [Python](Python/Extra/Interview-DSA/33_increasing_subsequence.py) | [300](https://leetcode.com/problems/longest-increasing-subsequence/) |
| 34 | LRU cache: remove the least recently used item | [C](C/Extra/Interview-DSA/34_lru_cache.c) | [C++](CPP/Extra/Interview-DSA/34_lru_cache.cpp) | [Python](Python/Extra/Interview-DSA/34_lru_cache.py) | [146](https://leetcode.com/problems/lru-cache/) |
| 35 | Word search in a grid (backtracking) | [C](C/Extra/Interview-DSA/35_word_search.c) | [C++](CPP/Extra/Interview-DSA/35_word_search.cpp) | [Python](Python/Extra/Interview-DSA/35_word_search.py) | [79](https://leetcode.com/problems/word-search/) |

## About the syllabus

The four year folders follow the MAKAUT B.Tech CSE syllabus (from session 2018-19). Newer batches may have different subject codes, so check yours on the MAKAUT website.

Not included: shell scripting and Linux process programs (`fork`, signals), Java and R programs, and hardware labs.

## Licence

[MIT](LICENSE): you can use, change and share this code. Please keep the copyright notice.
