#pragma once

#include <atomic>
#include <concepts>
#include <type_traits>

namespace lockfree {
template <typename T>
concept LockFree = std::atomic<T>::is_always_lock_free;

template <typename T>
concept NothrowMoveable =
    std::movable<T> && std::is_nothrow_move_constructible_v<T> &&
    std::is_nothrow_move_assignable_v<T>;

template <typename T>
concept NothrowCopyable = std::copyable<T> //
    && std::is_nothrow_copy_constructible_v<T> &&
    std::is_nothrow_copy_assignable_v<T>;

template <typename T>
concept Storable = NothrowCopyable<T> || NothrowMoveable<T>;

template <typename T>
concept UnsignedIndex = std::unsigned_integral<T>;
} // namespace lockfree