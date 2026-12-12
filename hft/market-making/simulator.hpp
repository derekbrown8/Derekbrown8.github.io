#pragma once

#include "../matching-engine/book.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <random>
#include <vector>

namespace hft {
struct Event {
    Price mid;
    Side aggressor;
    Price reach;
    Price next_mid;
};

inline std::vector<Event> tape(std::uint32_t seed, std::size_t count) {
    std::mt19937 rng(seed);
    Price mid = 1000000;
    std::vector<Event> events;
    events.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        const bool buy = (rng() & 1u) != 0;
        const Price reach = rng() % 10 == 0 ? 2 : 1;
        const auto draw = rng() % 100;
        // Aggressor direction predicts some of the next move (adverse selection).
        const Price move = draw < 45 ? 1 : draw < 60 ? 2 : draw < 70 ? -1 : 0;
        const Price next = mid + (buy ? move : -move);
        events.push_back({mid, buy ? Side::buy : Side::sell, reach, next});
        mid = next;
    }
    return events;
}

struct Result {
    std::int64_t fills = 0, buys = 0, sells = 0;
    std::int64_t cash = 0, equity = 0, drawdown = 0;  // hundredths of a tick
    int inventory = 0, peak_position = 0;
    double mean_abs_position = 0;
};
struct QuotePair { Price bid, ask; };

// With inventory control, retreat one tick on the side that adds exposure.
inline QuotePair quote(Price mid, int inventory, bool skew) {
    return {mid - 1 - (skew && inventory >= 2),
            mid + 1 + (skew && inventory <= -2)};
}

inline Result simulate(const std::vector<Event>& events, std::size_t delay,
                       bool skew, int limit = 10, int fee = 5) {
    if (limit <= 0 || fee < 0) throw std::invalid_argument("Invalid risk settings");
    Book book;
    Result result;
    std::int64_t high = 0, exposure = 0;
    std::vector<QuotePair> decisions;
    decisions.reserve(events.size());
    std::vector<Trade> trades;
    trades.reserve(1);
    for (std::size_t i = 0; i < events.size(); ++i) {
        const Event& event = events[i];
        // Decisions use only pre-trade information. Apply a fixed event lag.
        decisions.push_back(quote(event.mid, result.inventory, skew));
        if (i < delay) continue;
        const auto [bid, ask] = decisions[i - delay];
        // Cancel and replace at arrival. Enforce limits using live inventory.
        book.cancel(1);
        book.cancel(2);
        if (result.inventory < limit) book.submit({1, Side::buy, bid, 1}, trades);
        if (result.inventory > -limit) book.submit({2, Side::sell, ask, 1}, trades);
        const auto price = event.mid + (event.aggressor == Side::buy ? event.reach : -event.reach);
        book.submit({3, event.aggressor, price, 1}, trades, Tif::ioc);
        for (const auto& trade : trades) {
            const int change = trade.maker == 1 ? 1 : -1;
            result.inventory += change;
            result.cash -= change * trade.price * 100 + fee;
            ++result.fills;
            if (change > 0) ++result.buys;
            else ++result.sells;
        }
        result.equity = result.cash + result.inventory * event.next_mid * 100;
        high = std::max(high, result.equity);
        result.drawdown = std::max(result.drawdown, high - result.equity);
        result.peak_position = std::max(result.peak_position, std::abs(result.inventory));
        exposure += std::abs(result.inventory);
    }
    if (!events.empty()) result.mean_abs_position = static_cast<double>(exposure) / events.size();
    return result;
}
}  // namespace hft
