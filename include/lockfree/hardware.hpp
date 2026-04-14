#pragma once
#include <new>

namespace lockfree {

/**
 * @brief Hardware cache line size.
 * Used to prevent "False Sharing", where multiple threads try to update data on
 * the same cache line. We use a default of 64 bytes if the compiler cannot
 * provide the exact size.
 */
#ifdef __cpp_lib_hardware_interference_size
using std::hardware_constructive_interference_size;
using std::hardware_destructive_interference_size;
#else
constexpr std::size_t hardware_destructive_interference_size = 64;
constexpr std::size_t hardware_constructive_interference_size = 64;
#endif

/**
 * @struct CacheLineAligned
 * @brief Utility for aligning data to cache line boundaries.
 * Prevents false sharing for the wrapped type T.
 */
template <typename T>
struct alignas(hardware_destructive_interference_size) CacheLineAligned {
    T value;
};

}  // namespace lockfree
