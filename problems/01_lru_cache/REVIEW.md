# Round 1 review: Thread-safe LRU Cache

**Date:** 2026-12-16 · **Duration:** 60 min (3 min paused for git trouble)
**Submitted code:** `solution.cpp` (commit `905f8b2`), does not compile (8 errors), so the hidden tests (15) were not run.

## Verdict: No hire for this round (yet)

The design instincts are there: you picked the right data structures and spotted the key concurrency
point. The round was lost on **implementation** and **time management**: no compiling code after 60 minutes,
and the core pointer manipulation was not worked out.

## Scorecard

| Area | Score | Notes |
|---|---|---|
| Requirements gathering | 2/5 | Asked about data types, complexity, capacity, threads. Asked about eviction although it was in the prompt. Never resolved `put` on an existing key or capacity 0 despite three prompts. |
| API design | 2/5 | First proposal `bool get(K key, V value)` cannot return the value (by-value out parameter) and needs a default constructor. Did not know `std::optional`. Keys passed by value. |
| Data structures | 3/5 | Hash map + doubly linked list, O(1) reasoning correct. Node stores the key, which is needed for eviction. |
| Concurrency | 3/5 | **Strong point:** recognised that `get` mutates the recency order, so get/put must share one mutex. Did not know why `shared_mutex` doesn't help, and Q5 (contention) was unanswered. |
| Implementation | 1/5 | Does not compile. `move_at_front` mixes "find in map" with list logic, sets `temp->prev = temp->next`, never unlinks neighbours or updates `tail`. No capacity, no eviction, no mutex, `get` empty. |
| Communication and time | 2/5 | Design took ~15 min; first code pushed at ~33 min; ~15 min of silence while coding. |

## Bugs and issues in the submitted code
1. **Does not compile:** missing `#include <unordered_map>` and `std::`; `remove()` has no return type;
   `key`/`temp` used before declaration in `move_at_front`.
2. **`Node(K k, V v) { key = k; value = v; }`** default-constructs `key`/`value`, then assigns them,
   so `LRUCache<int, UserProfile>` (no default constructor) fails to compile. Use a member initializer list:
   `Node(const K& k, const V& v) : key(k), value(v) {}`.
3. **`put` on an existing key** created a second node (corrected verbally): stale node in the list,
   memory leak, and a later eviction of the stale node would erase the *live* map entry.
4. **`move_at_front`** has wrong pointer logic (see the table below) and handles two jobs (lookup and
   linking). Split it into `unlink(node)` and `insert_front(node)`.
5. **No destructor** for raw-pointer nodes: every node leaks. Copying the cache was not considered
   (delete the copy constructor and copy assignment, or use `std::list`).
6. `NULL` instead of `nullptr`; unused `<thread>` / `<condition_variable>` includes.

## What a passing solution needed
- `std::optional<V> get(const K&)`, `void put(const K&, const V&)`, `size_t size() const`.
- Dummy head and tail nodes, so `unlink` and `insert_front` need no null checks:

| Operation | Pointer assignments |
|---|---|
| `unlink(B)` | `B->prev->next = B->next; B->next->prev = B->prev;` |
| `insert_front(B)` | `B->next = head->next; B->prev = head; head->next->prev = B; head->next = B;` |

- `get`: lock → find → unlink + insert_front → return copy of value.
- `put`: lock → if capacity 0 return → if present: overwrite + move to front → else if full: take
  `tail->prev`, `map.erase(node->key)`, unlink, delete → create node, insert_front, add to map.
- `mutable std::mutex`, locked with `std::lock_guard` in `get`, `put` **and** `size`.
- Destructor that frees all nodes; copying deleted.

## Communication

**What went well**
- **You asked questions before coding** about data types, complexity, capacity and threads.
- **You reasoned out loud about locking.** Your explanation of why `get` and `put` must share a mutex
  showed real understanding.
- **You admitted mistakes quickly.** "I made a mistake, since key would be unique we need overwrite"
  is exactly the right reaction.
- **You were honest when you didn't know something**, for example `shared_mutex`.

**What to fix**
1. **Listen to the problem statement.** You asked about the eviction policy after it had been stated.
   Repeat the problem back in your own words first, to show you heard it.
2. **Answer the question you were asked.** Three questions were skipped several times: `put` on an
   existing key, capacity 0, and the data structures. Skipped questions look like avoidance. If you
   want to come back to one later, say so: "Good point, I'll handle capacity 0 as a no-op."
3. **Don't make requirement decisions silently in code comments.** The comment *"will we consider
   duplicate value… I am going with later option"* is a question for the interviewer, and asking it
   would have prevented the bug.
4. **Offer an alternative instead of only "I don't know".**
   - Instead of: "I don't know how to use optional."
   - Say: "I'm not fluent with `std::optional`. Can I use `bool get(const K&, V& out)` for now and
     switch later?"
   - Instead of: "Sorry, not sure about shared_mutex."
   - Say: "I haven't used it, but if it allows many readers at once, it would only help if `get` were
     read-only, and here it moves the node."
5. **Be precise.** "A and C need to be changed and then head" sounds like a guess. Name each pointer.
   If you can't, say "let me draw it" and work it out step by step.
6. **Don't go silent.** There were about 15 minutes without a word, and two check-ins went unanswered.
   Give a one-line update every 5 minutes, for example "Writing unlink now", "Stuck on the tail case",
   or "get done, starting put".
7. **Present the design in one structured message, not in pieces.** Lead with the conclusion, then
   the reasons. Use short sentences instead of one long run-on.

**A 60-second design summary template** (say it before you code)
> "API: `optional<V> get(const K&)`, `void put(const K&, const V&)`, `size()`. Existing key: overwrite
> and move to front. Capacity 0: store nothing. Data structures: hash map from key to node, plus a
> doubly linked list with dummy head and tail, most recent at the front, so get, put and evict are all
> O(1). Locking: one mutex for everything, because even `get` reorders the list. I'll build it
> single-threaded first, then add the lock. Any concerns before I start?"

## Answers to the follow-up questions
- **Why not `std::shared_mutex`?** An LRU `get` is a *write*: it relinks the node. Two threads
  holding a shared lock would corrupt the list. `get` needs the exclusive lock, so a reader-writer lock
  gives no benefit.
- **Q5: one mutex is a bottleneck with 64 threads. What then?** **Sharding:** keep N independent LRU
  caches, each with its own mutex, and pick the shard with `hash(key) % N`. Contention drops by about N×.
  Trade-off: eviction is LRU *per shard* (approximate globally), and capacity is split between shards.
  Also keep critical sections short (e.g. build the new node before taking the lock).

## Practice plan before the next round
1. **Linked-list drill:** write `unlink` and `insert_front` with dummy nodes from memory, 5 times, until
   it takes under 3 minutes.
2. **Modern C++ basics:** `std::optional`, member initializer lists, `const K&` parameters,
   `std::lock_guard`, `mutable` mutex, rule of three/five, `std::list::splice`.
3. **Time-boxing:** clarify and design in at most 10 minutes. Get a single-threaded version compiling by
   about 30 minutes, then add locking. Push every 10 minutes and talk while you code.
4. **Retry this problem** in 45 minutes with `README.md` (now restored) and aim for 15/15 hidden tests.
