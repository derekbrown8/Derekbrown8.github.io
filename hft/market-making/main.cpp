#include "simulator.hpp"
#include <iomanip>
#include <iostream>

int main() {
    using namespace hft;
    const auto events = tape(42, 100000);
    std::cout << "policy,delay_events,fills,end_inventory,peak_abs_inventory,"
                 "mean_abs_inventory,net_ticks,max_drawdown_ticks\n"
              << std::fixed << std::setprecision(2);
    for (bool skew : {false, true}) {
        for (std::size_t delay : {0, 1, 5, 10}) {
            auto r = simulate(events, delay, skew);
            if (r.peak_position > 10 || r.buys - r.sells != r.inventory ||
                r.cash + r.inventory * events.back().next_mid * 100 != r.equity) return 1;
            std::cout << (skew ? "inventory" : "fixed") << ',' << delay << ','
                      << r.fills << ',' << r.inventory << ',' << r.peak_position << ','
                      << r.mean_abs_position << ',' << r.equity / 100.0 << ','
                      << r.drawdown / 100.0 << '\n';
        }
    }
}
