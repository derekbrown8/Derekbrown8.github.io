#include "../market-data/spsc.hpp"
#include "../market-making/simulator.hpp"
#include <iostream>
#include <thread>

using namespace hft;
using enum Side;
#define CHECK(expr) do { if (!(expr)) throw std::logic_error(#expr); } while (false)

void matching_examples() {
    Book book;
    std::vector<Trade> fills;
    CHECK(!book.best(buy) && !book.best(sell));
    book.submit({1, sell, 102, 3}, fills);
    book.submit({2, sell, 101, 5}, fills);
    book.submit({3, sell, 101, 7}, fills);
    book.submit({4, buy, 102, 9}, fills);
    CHECK((fills == std::vector<Trade>{{2,4,101,5}, {3,4,101,4}}));
    CHECK(book.best(sell) == 101 && !book.cancel(2));
    CHECK(book.submit({5, buy, 103, 10}, fills, Tif::ioc) == 4);
    CHECK((fills == std::vector<Trade>{{3,5,101,3}, {1,5,102,3}}));
    CHECK(book.snapshot().empty());
    book.submit({1, buy, 100, 4}, fills);
    for (Order bad : {Order{1,sell,99,2}, Order{2,buy,0,2}, Order{3,sell,99,0}}) {
        bool rejected = false;
        try { book.submit(bad, fills); }
        catch (const std::invalid_argument&) { rejected = true; }
        CHECK(rejected && book.snapshot().size() == 1);
    }
    CHECK(book.cancel(1) && !book.cancel(1));
}

// A deliberately slow independent oracle scans arrival order for the best maker.
struct Reference {
    std::vector<Order> live;
    std::vector<Trade> fills;

    Qty submit(Order o, Tif tif) {
        fills.clear();
        while (o.qty) {
            auto best = live.end();
            for (auto it = live.begin(); it != live.end(); ++it) {
                if (it->side == o.side) continue;
                if (o.side == buy && it->price > o.price) continue;
                if (o.side == sell && it->price < o.price) continue;
                if (best == live.end() ||
                    (o.side == buy ? it->price < best->price : it->price > best->price))
                    best = it;
            }
            if (best == live.end()) break;
            auto qty = std::min(o.qty, best->qty);
            fills.push_back({best->id, o.id, best->price, qty});
            o.qty -= qty;
            best->qty -= qty;
            if (!best->qty) live.erase(best);
        }
        if (o.qty && tif == Tif::gtc) live.push_back(o);
        return o.qty;
    }
};

void differential() {
    Book book;
    Reference ref;
    std::mt19937 rng(77);
    std::vector<Trade> fills;
    for (Id i = 1; i <= 50000; ++i) {
        if (!ref.live.empty() && rng() % 5 == 0) {
            auto it = ref.live.begin() + static_cast<std::ptrdiff_t>(rng() % ref.live.size());
            CHECK(book.cancel(it->id));
            ref.live.erase(it);
        } else {
            const Order o{i, rng() % 2 ? buy : sell, 90 + static_cast<Price>(rng() % 21),
                          static_cast<Qty>(1 + rng() % 20)};
            const auto tif = rng() % 4 ? Tif::gtc : Tif::ioc;
            CHECK(book.submit(o, fills, tif) == ref.submit(o, tif));
            CHECK(fills == ref.fills);
        }
        auto expected = ref.live;
        std::stable_sort(expected.begin(), expected.end(), [](Order a, Order b) {
            if (a.side != b.side) return a.side == buy;
            return a.side == buy ? a.price > b.price : a.price < b.price;
        });
        CHECK(expected == book.snapshot());
        if (book.best(buy) && book.best(sell)) CHECK(book.best(buy) < book.best(sell));
    }
}

void queue_tests() {
    SpscRing<int, 2> q;
    int x = -1;
    CHECK(!q.try_pop(x) && x == -1);
    CHECK(q.try_push(10) && q.try_push(11) && !q.try_push(12));
    CHECK(q.try_pop(x) && x == 10 && q.try_push(12));
    CHECK(q.try_pop(x) && x == 11 && q.try_pop(x) && x == 12 && !q.try_pop(x));
    SpscRing<std::uint64_t, 8> small;
    constexpr std::uint64_t n = 1000000;
    std::thread producer([&] {
        for (std::uint64_t i = 0; i < n; ++i)
            while (!small.try_push(i)) std::this_thread::yield();
    });
    bool ok = true;
    for (std::uint64_t i = 0; i < n; ++i) {
        std::uint64_t value = 0;
        while (!small.try_pop(value)) std::this_thread::yield();
        ok &= value == i;
    }
    producer.join();
    CHECK(ok);
}

void simulation_tests() {
    // Sell at 101 then buy at 99. Two fees of 0.05 leave 1.90 ticks.
    std::vector<Event> round_trip{{100,buy,1,100}, {100,sell,1,100}};
    auto flat = simulate(round_trip, 0, false);
    CHECK(flat.fills == 2 && flat.equity == 190 && flat.inventory == 0);
    CHECK(simulate(round_trip, 2, true).fills == 0);
    std::vector<Event> stale{{100,buy,1,103}, {103,buy,1,104}};
    auto late = simulate(stale, 1, false);
    CHECK(late.equity == -305 && late.drawdown == 305 && late.inventory == -1);
    std::vector<Event> run(100, {100,sell,1,100});
    CHECK(simulate(run, 0, true).inventory == 2);
    CHECK(simulate(run, 4, false, 3).inventory == 3);
    CHECK(simulate({}, 0, false).equity == 0);
    for (auto seed : {1u, 42u, 101u}) {
        auto events = tape(seed, 10000);
        for (bool skew : {false,true}) {
            auto r = simulate(events, 5, skew, 4);
            CHECK(r.peak_position <= 4 && r.buys + r.sells == r.fills);
            CHECK(r.buys - r.sells == r.inventory);
            CHECK(r.cash + r.inventory * events.back().next_mid * 100 == r.equity);
        }
    }
}

int main() {
    matching_examples();
    std::cout << "PASS matching examples and rejection paths\n";
    differential();
    std::cout << "PASS 50,000 matching requests vs independent reference\n";
    queue_tests();
    std::cout << "PASS ring boundaries and 1,000,000 ordered transfers\n";
    simulation_tests();
    std::cout << "PASS fill accounting, stale quotes, inventory caps and three seeds\n";
}
