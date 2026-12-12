#include "spsc.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <latch>
#include <mutex>
#include <thread>
#include <vector>

using Clock = std::chrono::steady_clock;
constexpr std::size_t capacity = 1024;
struct Quote {
    std::uint64_t sequence;
    int bid, ask;
    Clock::time_point sent;
};

// Same payload, capacity and retry policy as the atomic queue.
class LockedRing {
    std::array<Quote, capacity> slots_{};
    std::size_t read_ = 0, write_ = 0;
    std::mutex lock_;
public:
    bool try_push(const Quote& q) {
        std::lock_guard guard(lock_);
        if (write_ - read_ == capacity) return false;
        slots_[write_++ % capacity] = q;
        return true;
    }
    bool try_pop(Quote& q) {
        std::lock_guard guard(lock_);
        if (write_ == read_) return false;
        q = slots_[read_++ % capacity];
        return true;
    }
};

template<class Queue>
bool replay(const char* label) {
    constexpr std::size_t count = 1000000, stride = 64;
    Queue queue;
    std::vector<long long> delays;
    delays.reserve(count / stride);
    std::latch ready(1), start(1);
    std::thread producer([&] {
        ready.count_down();
        start.wait();
        for (std::size_t i = 0; i < count; ++i) {
            int bid = 10000 + static_cast<int>(i % 31);
            Quote q{i, bid, bid + 2, {}};
            if (i % stride == 0) q.sent = Clock::now();
            while (!queue.try_push(q)) std::this_thread::yield();
        }
    });

    ready.wait();
    const auto begin = Clock::now();
    start.count_down();
    bool valid = true;
    for (std::size_t i = 0; i < count; ++i) {
        Quote q{};
        while (!queue.try_pop(q)) std::this_thread::yield();
        if (i % stride == 0)
            delays.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(
                Clock::now() - q.sent).count());
        const int bid = 10000 + static_cast<int>(i % 31);
        valid &= (q.sequence == i && q.bid == bid && q.ask == bid + 2);
    }
    double seconds = std::chrono::duration<double>(Clock::now() - begin).count();
    producer.join();
    std::sort(delays.begin(), delays.end());
    std::cout << label << " " << count / seconds / 1e6 << " million quotes/s"
              << " | p50 " << delays[delays.size()/2] << " ns"
              << " | p99 " << delays[delays.size()*99/100] << " ns"
              << " | " << (valid ? "verified" : "CORRUPT") << '\n';
    return valid;
}

int main() {
    using AtomicRing = hft::SpscRing<Quote, capacity>;
    const bool baseline = replay<LockedRing>("Mutex");
    const bool candidate = replay<AtomicRing>("SPSC ");
    return baseline && candidate ? 0 : 1;
}
