# Price-time priority matching engine

[Order book](book.hpp) · [Example and benchmark](main.cpp) · [Tests](../tests/main.cpp)

If two sellers offer the same price, the earlier order trades first. A better price outranks arrival time. This single-writer implementation uses integer ticks and quantities so comparisons remain exact.

## Follow one order

| Action | Result |
|---|---|
| Sell 5 at 101, then sell 8 at 101 | Orders 1 and 2 share a price level in arrival order. |
| Sell 4 at 102 | Order 3 opens a second level. |
| Cancel order 2 | Only order 1 remains at 101. |
| Buy 7 with a limit of 102 | The buyer pays 101 for 5 units and 102 for 2. Order 3 has 2 left. |

Good-till-cancelled orders rest any unmatched quantity. Immediate-or-cancel orders discard the remainder. The return value reports unfilled quantity for either policy. The book rejects zero quantity, nonpositive price and a duplicate live ID. A completed or canceled ID may be reused.

## Data structures

Ordered maps keep the best price at the front. Each price owns a FIFO linked list. A hash table maps live IDs to stable list iterators. With L active levels, insertion and cancellation each take O(log L) time plus expected constant hash work. Matching visits the best level and removes filled makers in amortized constant time per fill. Snapshots copy the full book.

[The reference implementation](../tests/main.cpp) instead scans an arrival-ordered vector for every match. A fixed seed generates 50,000 operations. After each one the test compares the full queue order and quantities, plus each trade and residual quantity on submission.

## Benchmark

Run `python run.py matching-engine --runs 5` from the [parent folder](../). Each run warms up for 10,000 cycles. The timed loop performs three resting submissions, one cancellation and a sell that sweeps two price levels. Across 200,000 cycles that yields one million requests and 400,000 trades.

Median throughput was **8.89 million requests per second** in the [sample runs](../benchmarks.csv). The small, repeated book is cache friendly. Deeper books, dynamic allocations and a changing order mix can materially change throughput. This measures in-process matching only.
