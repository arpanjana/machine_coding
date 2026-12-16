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

## Workflow for a round (VS Code)
One-time setup: clone the repo, open the folder in VS Code, install the recommended C/C++ extension,
and make sure `g++` is installed (macOS: `xcode-select --install`; Windows: use WSL).

1. `git pull` and open `problems/<NN_name>/README.md` for the problem.
2. **Terminal → Run Task → "Start interview timer (60 min)"**.
3. Write the code in `problems/<NN_name>/solution.cpp`, keeping the class name and method signatures
   from the README. A `main()` for your own testing is fine; the judge renames it.
4. Test with **Ctrl/Cmd+Shift+B** (build & run the open file). Two more tasks run your code under
   AddressSanitizer or ThreadSanitizer, the same checks the judge uses.
5. Commit and push, then tell Claude **"submit"**.
6. Claude pulls, runs the hidden tests and reports each failing test by name and by what it checks:
   - `WRONG ANSWER`: a check failed
   - `TIMEOUT`: deadlock, infinite loop or too slow (not O(1) where O(1) is required)
   - `DATA RACE`: ThreadSanitizer found unsynchronised access
   - `MEMORY/UB ERROR`: AddressSanitizer/UBSan found a leak, use-after-free or UB
   - `CRASH`: the process died
7. Fix and resubmit as many times as you like, then Claude reviews the code and commits `REVIEW.md`.

## Rounds
| # | Problem | Topics | Status |
|---|---------|--------|--------|
| 1 | [LRU Cache](problems/01_lru_cache/README.md) | hashmap + linked list, templates, mutex | attempted 2026-12-16, no hire: [review](problems/01_lru_cache/REVIEW.md) |

Earlier solutions: `AsyncLogger.cpp`, `Trie_implementation.cpp`.
