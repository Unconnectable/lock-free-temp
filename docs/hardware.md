# 硬件抽象与性能优化 (Hardware)

## 1. 概述

在追求极致性能的无锁库中,代码逻辑的正确性只是第一步,**硬件亲和性**(Hardware Affinity)决定了最终的吞吐量.`hardware.hpp` 主要解决现代多核 CPU 架构下的缓存竞争问题.

## 2. 伪共享 (False Sharing) 的解决方案

### 核心原理

现代 CPU 以“缓存行”(Cache Line,通常为 64 字节)为基本单位进行内存同步.如果两个频繁更新的变量(如生产者索引和消费者索引)位于同一个缓存行:

- 核心 A 更新变量 1 会导致核心 B 的整个缓存行失效.
- 核心 B 更新变量 2 也会导致核心 A 失效.
- 这种现象被称为**伪共享**,它会将多核并行的性能拉低到单核甚至更差.

### `hardware_destructive_interference_size`

- 我们通过 C++17 引入的特性自动获取系统的缓存行大小.
- 在无法自动探测的平台上,默认设为常见的 **64 字节**.

### `CacheLineAligned<T>` 封装类

- 这是一个便捷的封装工具,利用 `alignas` 关键字将类型 `T` 强制对齐到缓存行边界.
- **作用**: 确保变量在内存中独立占用缓存行,从物理层面消除伪共享.

## 3. 调用关系

- **被调用者**: 由 `RingBuffer` 的索引头(Head)和尾(Tail)使用.
- **使用者**: 库的实现者.在定义跨线程共享的原子变量时,必须使用此封装.

## 4. 使用代码示例

```cpp
// 错误做法:两个原子变量可能在同一缓存行
std::atomic<size_t> producer_idx;
std::atomic<size_t> consumer_idx;

// 正确做法:物理隔离,性能极高
lockfree::CacheLineAligned<std::atomic<size_t>> producer_idx;
lockfree::CacheLineAligned<std::atomic<size_t>> consumer_idx;
```
