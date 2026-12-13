# Machine Coding Interview Practice

Mock machine-coding rounds in C++17: Claude sets a problem, I write the solution, a judge runs
**hidden tests** against it, and Claude reviews the code.

## Layout
```
problems/
  01_lru_cache/
    README.md      <- problem statement and required API
    solution.cpp   <- write the solution here
    REVIEW.md      <- feedback, added after the round
judge/
  run_hidden_tests.sh  <- compiles solution + hidden tests, runs each test in isolation
  mini_test.hpp        <- tiny test framework (TEST / CHECK / CHECK_EQ)
  judge_main.cpp       <- judge entry point
```
The hidden tests are **not** in this repository.

## Workflow for a round
1. Pull the branch and open `problems/<NN_name>/README.md`.
2. Write the code in `problems/<NN_name>/solution.cpp`. Keep the class name and method signatures
   from the README. A `main()` for your own testing is fine; the judge renames it.
3. Try it yourself: `g++ -std=c++17 -pthread problems/<NN_name>/solution.cpp -o /tmp/a && /tmp/a`
4. Commit and push, then tell Claude **"submit"**. (Or paste the code into the chat.)
5. Claude runs the hidden tests and reports each failing test by name and by what it checks:
   - `WRONG ANSWER`: a check failed
   - `TIMEOUT`: deadlock, infinite loop or too slow (not O(1) where O(1) is required)
   - `DATA RACE`: ThreadSanitizer found unsynchronised access
   - `MEMORY/UB ERROR`: AddressSanitizer/UBSan found a leak, use-after-free or UB
   - `CRASH`: the process died
6. Fix and resubmit as many times as you like, then get the code review.
7. The final solution and `REVIEW.md` are committed to the repo.

## Rounds
| # | Problem | Topics | Status |
|---|---------|--------|--------|
| 1 | [LRU Cache](problems/01_lru_cache/README.md) | hashmap + linked list, templates, mutex | in progress |

Earlier solutions: `AsyncLogger.cpp`, `Trie_implementation.cpp`.
