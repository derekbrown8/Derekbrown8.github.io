#include "book.hpp"
#include <chrono>
#include <iostream>

int main() {
    using namespace hft;
    using enum Side;
    Book book;
    std::vector<Trade> fills;
    book.submit({1, sell, 101, 5}, fills);
    book.submit({2, sell, 101, 8}, fills);
    book.submit({3, sell, 102, 4}, fills);
    book.cancel(2);
    book.submit({4, buy, 102, 7}, fills);
    for (const auto& t : fills)
        std::cout << "Maker " << t.maker << " sold " << t.qty << " @ " << t.price << '\n';
    std::cout << "Best ask " << book.best(sell).value() << "\n";

    // Each cycle starts and ends flat. No input generation or I/O in the timer.
    Book bench;
    fills.reserve(2);
    auto cycle = [&](Id id) {
        bench.submit({id, buy, 100, 5}, fills);
        bench.submit({id+1, buy, 100, 3}, fills);
        bench.submit({id+2, buy, 99, 4}, fills);
        bench.cancel(id+1);
        bench.submit({id+3, sell, 99, 9}, fills);
        return fills.size();
    };
    for (Id i = 0; i < 10000; ++i) cycle(4*i);
    constexpr Id cycles = 200000;
    std::size_t trades = 0;
    auto start = std::chrono::steady_clock::now();
    for (Id i = 0; i < cycles; ++i) trades += cycle(4*i);
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    if (trades != 2*cycles || !bench.snapshot().empty()) return 1;
    std::cout << cycles*5 << " requests, " << trades << " trades, "
              << cycles*5 / seconds / 1e6 << " million requests/s\n";
}
