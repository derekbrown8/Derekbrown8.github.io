#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace hft {
using Price = std::int64_t;  // ticks
using Qty = std::uint32_t;
using Id = std::uint64_t;

enum class Side { buy, sell };
enum class Tif { gtc, ioc };

struct Order {
    Id id;
    Side side;
    Price price;
    Qty qty;
    bool operator==(const Order&) const = default;
};

struct Trade {
    Id maker;
    Id taker;
    Price price;
    Qty qty;
    bool operator==(const Trade&) const = default;
};

// One symbol, one writer. List iterators stay valid when other orders leave.
class Book {
    using Queue = std::list<Order>;
    std::map<Price, Queue, std::greater<Price>> bids_;
    std::map<Price, Queue> asks_;
    std::unordered_map<Id, Queue::iterator> live_;

    template<class Levels>
    void rest(Levels& levels, Order order) {
        auto& queue = levels[order.price];
        auto it = queue.insert(queue.end(), order);
        live_.emplace(order.id, it);
    }

    template<class Levels, class Crosses>
    void match(Levels& levels, Order& incoming, Crosses crosses, std::vector<Trade>& fills) {
        while (incoming.qty && !levels.empty()) {
            auto best = levels.begin();
            if (!crosses(best->first, incoming.price)) break;
            auto& queue = best->second;
            auto& maker = queue.front();
            const Qty traded = std::min(maker.qty, incoming.qty);
            fills.push_back({maker.id, incoming.id, maker.price, traded});
            incoming.qty -= traded;
            maker.qty -= traded;
            if (!maker.qty) {
                live_.erase(maker.id);
                queue.pop_front();
                if (queue.empty()) levels.erase(best);
            }
        }
    }

    template<class Levels>
    static void unlink(Levels& levels, Queue::iterator it) {
        auto level = levels.find(it->price);
        level->second.erase(it);
        if (level->second.empty()) levels.erase(level);
    }

public:
    Book() = default;
    // The ID index holds iterators into this specific book.
    Book(const Book&) = delete;
    Book& operator=(const Book&) = delete;

    // Returns unfilled quantity, resting for GTC and discarded for IOC.
    // The caller can reuse the same output buffer across requests.
    Qty submit(Order order, std::vector<Trade>& fills, Tif tif = Tif::gtc) {
        if (!order.qty || order.price <= 0 || live_.contains(order.id))
            throw std::invalid_argument("Invalid quantity, price or duplicate live ID");
        fills.clear();
        if (order.side == Side::buy) {
            match(asks_, order, std::less_equal<Price>{}, fills);
            if (order.qty && tif == Tif::gtc) rest(bids_, order);
        } else {
            match(bids_, order, std::greater_equal<Price>{}, fills);
            if (order.qty && tif == Tif::gtc) rest(asks_, order);
        }
        return order.qty;
    }

    bool cancel(Id id) {
        auto pos = live_.find(id);
        if (pos == live_.end()) return false;
        auto it = pos->second;
        if (it->side == Side::buy) unlink(bids_, it);
        else unlink(asks_, it);
        live_.erase(pos);
        return true;
    }

    std::optional<Price> best(Side side) const {
        if (side == Side::buy && !bids_.empty()) return bids_.begin()->first;
        if (side == Side::sell && !asks_.empty()) return asks_.begin()->first;
        return std::nullopt;
    }

    std::vector<Order> snapshot() const {
        std::vector<Order> orders;
        orders.reserve(live_.size());
        auto append = [&](const auto& levels) {
            for (const auto& [price, queue] : levels)
                orders.insert(orders.end(), queue.begin(), queue.end());
        };
        append(bids_);
        append(asks_);
        return orders;
    }
};
}  // namespace hft
