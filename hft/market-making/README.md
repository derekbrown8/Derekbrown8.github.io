# Quote delay and inventory risk

[Simulator](simulator.hpp) · [Experiment](main.cpp) · [Results CSV](results.csv) · [Tests](../tests/main.cpp)

What happens to a market maker if a quote arrives after the reference price has moved? This experiment holds the incoming orders fixed and changes the quoting rule and the delay independently.

![Net ticks at delays of zero, one, five and ten events](delay.svg)

## Experiment

The simulator generates 100,000 events using MT19937 with seed 42. Every event has an equally likely buyer or seller. The incoming unit order reaches one tick away from the current midpoint, or two ticks about 10% of the time. After the trade, the midpoint moves one tick in the aggressor’s direction about 45% of the time, two ticks about 15%, one tick against it about 10% and otherwise stays put. This builds adverse selection into the experiment.

1. Observe the midpoint and current position before the next order. Fixed quotes sit one tick on either side. The inventory policy backs the bid off one more tick when long two or more units and moves the ask one tick higher when short two or more.
2. Deliver the decision made D events ago, cancel both prior quotes and place one unit on each permitted side. A live position check blocks exposure above ten units in either direction. No quote trades during the first D events.
3. Send the incoming immediate-or-cancel order through the [matching engine](../matching-engine/). A crossing order trades at the resting quote. Each fill costs 0.05 ticks.
4. Mark inventory at the next midpoint. Equity equals cash plus position times midpoint. Drawdown measures the largest decline from a previous equity peak, starting at zero.

## What changed?

At zero delay, the inventory policy reduced mean absolute inventory from **5.27 to 1.28 units**. It also traded less often and earned fewer simulated ticks. At one event of delay, fixed quotes lost 16,101.50 ticks and inventory-aware quotes lost 9,752.05 ticks. Both policies lost more as the lag increased on this path.

Only the simulated maker supplies liquidity. There is no competing queue, external order book, market impact or terminal liquidation cost. The model allows stale quotes to wait for the next incoming order. One event has no fixed duration. Results describe a single synthetic path and cannot establish real trading profitability.

Run `python run.py market-making` from the [parent folder](../) to reproduce the table. [Tests](../tests/main.cpp) include a two-fill round trip, a stale-quote loss, one-sided pressure and position checks across three seeds.
