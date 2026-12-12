# High-frequency trading systems in C++20

Three experiments examine different parts of a trading system. The matching engine determines who trades first. The queue measures how quickly a price update moves between threads. The simulator reuses the engine to measure how stale quotes change fills and inventory.

| Project | Question | Evidence |
|---|---|---|
| [Limit order book](matching-engine/) | Does the engine preserve price and arrival priority through partial fills and cancels? | Every fill and remaining order agreed with a reference model over 50,000 requests. |
| [Market data queue](market-data/) | How much does synchronization cost on a two-thread feed? | Median throughput was 70.0M quotes/s for the SPSC ring and 10.9M for the mutex ring in five local runs. |
| [Market-making simulation](market-making/) | What happens when quotes reach the market late? | On the same 100,000 synthetic events, a one-event lag erased the spread gains of both policies. |

![Marked profit and loss against quote delay for two policies](market-making/delay.svg)

## Try it locally

Use a C++20 compiler with thread support and Python 3.9+ for the build script. The C++ code uses only the standard library. From this folder, run the following commands.

```sh
python run.py
python run.py tests --debug
python run.py market-data --runs 5
```

The first command compiles and runs the tests and all three demos. Set the environment variable `CXX` to select another compiler. The debug option enables libstdc++ iterator checks. To skip Python, compile a single C++ program directly.

```sh
g++ -std=c++20 -O3 -pthread tests/main.cpp -o tests_runner
./tests_runner
```

## Reading the results

- [Test suite](tests/main.cpp) checks the matching rules, queue boundaries, message order, inventory limits and fee accounting. Checks run in release and debug builds.
- [Benchmark samples](benchmarks.csv) record five consecutive release runs on Windows x64 with GCC 15.2.0 (MinGW), an Intel Core i7-9750H and `-O3 -pthread`. Times include normal OS scheduling. Threads were unpinned.
- [Simulation results](market-making/results.csv) use artificial events. A delay counts events and has no conversion to the queue benchmark’s nanoseconds.

The examples run offline with no broker, exchange connection or external market data. Their purpose is to test mechanisms under explicit assumptions.
