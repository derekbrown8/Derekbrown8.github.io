#pragma once

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <type_traits>

namespace hft {
// Exactly one producer and one consumer. Full capacity is usable.
// Unsigned subtraction remains valid when the sequence counters wrap.
template<class T, std::size_t Capacity>
class SpscRing {
    static_assert(std::has_single_bit(Capacity), "Use a power-of-two capacity");
    static_assert(std::is_trivially_copyable_v<T>);
    static_assert(std::atomic<std::size_t>::is_always_lock_free);

    struct alignas(64) Cursor {
        std::atomic<std::size_t> value{0};
        std::size_t cached_peer = 0;  // private to the owner of this cursor
    };
    Cursor write_;
    Cursor read_;
    std::array<T, Capacity> slots_{};

public:
    bool try_push(const T& message) noexcept {
        const auto w = write_.value.load(std::memory_order_relaxed);
        if (w - write_.cached_peer == Capacity) {
            write_.cached_peer = read_.value.load(std::memory_order_acquire);
            if (w - write_.cached_peer == Capacity) return false;
        }
        slots_[w & (Capacity - 1)] = message;
        // Publish the payload only after the copy has completed.
        write_.value.store(w + 1, std::memory_order_release);
        return true;
    }

    bool try_pop(T& message) noexcept {
        const auto r = read_.value.load(std::memory_order_relaxed);
        if (r == read_.cached_peer) {
            read_.cached_peer = write_.value.load(std::memory_order_acquire);
            if (r == read_.cached_peer) return false;
        }
        message = slots_[r & (Capacity - 1)];
        // The producer can reuse this slot after the consumer finishes reading.
        read_.value.store(r + 1, std::memory_order_release);
        return true;
    }
};
}  // namespace hft
