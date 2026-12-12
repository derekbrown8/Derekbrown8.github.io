# Market data handoff between two threads

[Ring buffer](spsc.hpp) · [Replay benchmark](main.cpp) · [Tests](../tests/main.cpp)

One producer publishes synthetic bid and ask updates. One consumer verifies the sequence and both prices of every quote. The same million-message stream goes through a mutex-protected ring and a single-producer, single-consumer (SPSC) ring.

## Why the payload can be non-atomic

The producer writes a free slot and publishes its new cursor with a release store. An acquire load of that cursor lets the consumer read the completed payload. The consumer releases its read cursor after the copy, so the producer knows when reuse is safe. Each side caches the other cursor until it would otherwise report full or empty.

A power-of-two capacity lets the ring mask sequence numbers to slot indexes. The cursors occupy separate 64-byte-aligned structures. All 1,024 slots are available. A failed push leaves the queue unchanged. The demo retries with a thread yield. Additional producers or consumers would violate the ownership assumptions.

## Local benchmark

Run `python run.py market-data --runs 5` from the [parent folder](../). Each row below gives the median of five individual runs. The latency columns are medians of the per-run percentiles.

| Queue | Million quotes/s | p50 handoff | p99 handoff |
|---|---:|---:|---:|
| Mutex ring | 10.95 | 43.1 µs | 145.1 µs |
| SPSC ring | 69.99 | 0.5 µs | 1.5 µs |

The producer timestamps every 64th quote before the first enqueue attempt. The consumer reads the clock after dequeue. These measurements include backpressure, queue residence, scheduling and clock overhead. Throughput includes payload checks and timestamp sampling. Each run starts with the mutex version. The absence of thread pinning and warm-up can affect comparisons.

[Raw measurements](../benchmarks.csv) show SPSC throughput ranging from 60.1M to 93.9M quotes/s. The [stress test](../tests/main.cpp) uses just eight slots for one million consecutive transfers to exercise reuse under contention. Stress tests alone cannot prove a concurrent algorithm correct.
