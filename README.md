## Adaptive Subset-Sum Solver
A fast non-negative subset-sum protfolio with gcd optimizing, heuristic pruning and hybrid recursion.

## Introduction
- The simple yet classic subset-sum problem asks the question: Given a set and a target, determine whether the target is the sum of any subset of the given set. 
- The most common approaches to this problem are dynamic programming (`DP`) and meet-in-the-middle (`MITM`). `DP`, which charts out whether each number less than `target` is a subset-sum via an array, has a time complexity of `O(n*target)`, which makes it a powerful algorithm in cases where the target is small. `MITM` takes advantage of the divide-and-conquer idea, strictly cutting the set in half, reducing the time complexity to `O(2^{n/2})`. But both these algorithms on their own face certain respective drawbacks when given extreme datasets, while hybrid combinations and effective pruning could accelerate the solving process. 
- This is where my idea for an adaptive solver comes in.

## Core Algorithms & Optimizations
My initial idea is to heuristically prune the dataset. 
- First, **GCD Compression:** The greatest common divisor (`gcd`) of all the elements in the set is taken and judged along with `target`, to eliminate certain cases and effectively compress the space (and time) consumed in `DP`.
- Second, **Threshold Separation (Target/2):** In the function `subsetSum_HybridHeuristic`, the sorted set is divded into two smaller sets with the separating line `target/2`. As the numbers are non-negative, numbers in the larger set, if chosen to amount to the subset-sum, cannot coexist in the subset, which is processed in `Case 1`. `Case 2` in turn deals with a smaller set consisting only of numbers less than `target/2`, creating a problem easily solvable with recursion.
- Third, **Prefix-Sum Pruning:** In `Case 2` of the `HybridHeuristic` method previously mentioned, the prefix sum of the elements are calculated and compared with the current `target` minus the current largest element, to eliminate cases where it's impossible for the numerous minor elements to add up to `target`.

My second innovation is the **`HybridMITM`** algorithm.
- Conventionally the`MITM` algorithm strictly cuts the set in half, enumerates the subset-sums of each half-set, and iterates over each sorted half-set in search of partial sums adding up to `target`. In my case where I have already produced a more effective way of pruning, I reserved only the 'dividing-in-half' feature of MITM, modifying the new `target` according to the calculated partial sums, and handing the rest over to my original `HybridHeuristic` method. Thus, with appropriate judgements, my previous `HybridHeuristic` method avoids the time-complexity degradation into `O(2^n)`. 

## Hybrid Routing Structure
- In my router function `solve`, the key element is the function `subsetSum_HybridHeuristic`.
- First, after sorting the set and gcd pruning, `solve` judges whether target is small enough. If true, it directly calls the `subsetSumDP` function for maximum efficiency.
- Else if `target` is too big, `solve` samples the minimum, maximum, and median of the set. In most cases, it calls the `subsetSum_HybridHeuristic` function for further processing, which then decides whether to call `subsetSumDP`, itself, or `subsetSum_HybridMITM` (based on the length of the set, `len` and new `target`) to solve until `len` is small enough. If so, it executes the function `subsetSumHeuristic` to avoid more recursion and infinite loops.
- Specifically, when `target` is big and `len` is relatively big but acceptable for `MITM`, `solve` will directly pass the problem to `subsetSum_HybridMITM`. After proceeding through just half of the set, it calls `subsetSum_HybridHeuristic` again for more precise pruning and judgement.

- Here is my basic structure:
![Structure Map](images/Structure.png)

## Benchmark
Comparison between classic algorithms (Pure DFS, Pure DP, Pure MITM) and this adaptive hybrid solver:
![Benchmark Results](images/Comparison.png)

**Key takeaways from the benchmark:**
* **Test 3 (GCD reducible):** Pure DP takes `356 ms` to allocate and compute a massive 500,000-size array, while the Hybrid Solver scales down the problem via GCD and finishes in `0 ms`.
* **Test 4 (Big n, Big target):** Pure MITM takes `1214 ms` due to massive array generation and sorting, whereas the Hybrid routes the problem and finishes in `0 ms` / `1 ms`.
* **Test 5 (Adversarial: Unreachable target):** Pure `MITM` and Pure `DP` exhaust all combinations (taking `1196 ms` and `294 ms` respectively) before returning `false`. The Hybrid Solver instantly detects the impossibility via GCD/Odd-Even parity and terminates in `0 ms`.

## Compile and Run

This project is written in standard C++ (C++11 or later). You can compile it using `g++` (or any C++ compiler like `clang++`). 
Open your terminal in the **root directory** of the project (`Adaptive-Subset-Sum`) and run the following commands:

### For Windows (PowerShell / CMD):
```bash
g++ src/main.cpp src/solver.cpp -o subset_solver
.\subset_solver.exe
```

### For Mac / Linux / Git Bash
```bash
g++ src/main.cpp src/solver.cpp -o subset_solver
./subset_solver
```

## Project Structure
```text
Adaptive-Subset-Sum/
├── src/
│   ├── solver.cpp      # Core algorithm implementations (DP, MITM, Heuristics, Router)
│   ├── main.cpp        # Benchmark and test data generation
│   └── solver.h        # Function declarations and namespace
├── images/
│   ├── Structure.png   # Structure map
│   └── Comparison.png  # Benchmark results
└── README.md
```

## Challenges & Reflections
This is my second project, completed while learning recursion. Here are some of the challenges I encountered:
- **Infinite Mutual Recursion**: Ensuring that `HybridHeuristic` and `HybridMITM` didn't loop infinitely. This was solved by separating the `HybridHeuristic` and `Heuristic` functions, and enforcing strict length boundaries (retreating to pure `DFS` when `len` <= 15).
- **Boundary Conditions**: Handling edge cases like start > end and managing dynamic array resizing (`current_size`) during iterative subset-sum generation without causing memory overflow.
- **Space Complexity vs. Speed**: Balancing the iterative enumeration in `MITM` (which is fast but memory-intensive) with the recursive `Heuristic` (which is slower but uses O(n) space). 

## Originality Statement
While DP and MITM are classic algorithms, this project's originality lies in its adaptive combination of them. Specifically:
- The global GCD state-space compression.
- The `target/2` separation and prefix-sum pruning logic.
- The asymmetric `HybridMITM` which forces `O(2^{n/2})` bounds while feeding the remainder back to the `Heuristic` engine.
- The adaptive router using `O(1)` data sampling (min, max, median) to dynamically select the optimal algorithmic path. 

* The code for the clocking part in `main` was aided by AI. AI should also be given partial credit for the idea of using GCD as optimization and the sampling method. Other code implementations and ideas are original.

## Future Work
- Support for Negative Numbers: Currently, the solver assumes all inputs are non-negative. Handling negatives requires shifting the DP array or adapting the MITM to handle bidirectional sums.
- Frequency Compression: Adding support for multisets (arrays with many duplicate elements) by converting them to {value: count} maps to further prune the search space.
- CMake Integration: Providing a CMakeLists.txt for easier cross-platform building.