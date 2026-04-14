#pragma once
#include <atomic>
#include <concepts>
#include <type_traits>

/**
 * @namespace lockfree
 * @brief Industrial-grade lock-free data structures and utilities.
 */
namespace lockfree {

/**
 * @concept LockFree
 * @brief Checks if a type is always lock-free for atomic operations.
 * Modern lock-free algorithms require hardware-level support
 * (is_always_lock_free).
 */
template <typename T>
concept LockFree = std::atomic<T>::is_always_lock_free;

/**
 * @concept NothrowMovable
 * @brief Ensures a type can be moved without throwing exceptions.
 * Critical for maintaining invariants in lock-free containers.
 */
template <typename T>
concept NothrowMovable =
    std::movable<T> && std::is_nothrow_move_constructible_v<T> &&
    std::is_nothrow_move_assignable_v<T>;

/**
 * @concept NothrowCopyable
 * @brief Ensures a type can be copied without throwing ex~ceptions.
 */
template <typename T>
concept NothrowCopyable =
    std::copyable<T> && std::is_nothrow_copy_constructible_v<T> &&
    std::is_nothrow_copy_assignable_v<T>;

/**
 * @concept Storable
 * @brief Defines types that can be safely stored in lock-free structures.
 * Lock-free structures typically require elements to be either movable or
 * copyable without throwing exceptions to ensure thread safety during state
 * changes.
 */
template <typename T>
concept Storable = NothrowMovable<T> || NothrowCopyable<T>;

/**
 * @concept UnsignedIndex
 * @brief Concept for an unsigned integral type that can be used as an
 * index/size. Using unsigned types avoids issues with negative indices in
 * atomic arithmetic.
 */
template <typename T>
concept UnsignedIndex = std::unsigned_integral<T>;

} // namespace lockfree
