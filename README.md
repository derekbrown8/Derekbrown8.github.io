# Derek Brown

Computer Science and Mathematics · Southern Methodist University

## High-frequency trading systems in C++20

[Explore all three projects](hft/) · [Run the tests](hft/tests/main.cpp) · [Benchmark data](hft/benchmarks.csv)

| Project | What it demonstrates |
|---|---|
| [Limit order book](hft/matching-engine/) | Price-time priority, partial fills, cancellation and randomized testing against a reference model |
| [Market data queue](hft/market-data/) | Atomic synchronization, cache alignment and latency measurement against a mutex baseline |
| [Market-making simulator](hft/market-making/) | How quote delay and inventory controls affect simulated fills, drawdown and profit on synthetic events |

## Mathematics and data science

These five projects explore how model choices affect the answers we get from data. Each notebook includes the code, figures and results from a complete run. Open a project to see the question, findings and data requirements.

| Project | Main result | Data |
|---|---|---|
| [BBC news classification](news-classification/) | 96.4% test accuracy | Course archive required |
| [Finding communities in a social network](network-clustering/) | 32 / 34 members matched | Runs without external data |
| [Early activity and course outcomes](course-outcomes/) | 0.503 → 0.552 F1 at a 0.50 cutoff | Public dataset · team project |
| [Seasonal patterns in flight delays](flight-delays/) | +11.29 min mean arrival delay gap | Course CSV required |
| [When Newton’s method skips the nearest root](newton-method/) | +13 iterations at the double root | Runs without external data |

## Running the notebooks

GitHub can display each saved notebook without installation. To rerun the code locally, start in the folder containing this README with Python 3.10 and create a virtual environment.

```sh
python -m venv .venv
```

In Windows PowerShell, activate with `.venv\Scripts\Activate.ps1`. On macOS or Linux, use `source .venv/bin/activate`. Then run the following commands.

```sh
python -m pip install -r requirements.txt
python -m jupyter lab
```

Open the selected project’s `analysis.ipynb` and run all cells. The network and Newton notebooks are self-contained after setup. The course outcomes notebook can download its public data. Flight delays and news classification use separate course files described in their project folders.

These are portfolio editions of coursework. The course outcomes analysis was part of a team project. All five notebooks were run in Python 3.10 with the pinned analysis packages in [requirements.txt](requirements.txt).
