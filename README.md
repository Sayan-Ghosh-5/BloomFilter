# BloomFilter

# High-Performance C++ Bloom Filter

An ultra-fast, memory-efficient C++ implementation of the probabilistic data structure originally described in Burton H. Bloom's 1970 paper, *"Space/Time Trade-offs in Hash Coding with Allowable Errors"*. 

This project was built from scratch to demonstrate low-level memory management, algorithmic optimization, and bitwise manipulation. It guarantees **zero false negatives** with a mathematically predictable false positive rate.

## 🧠 Technical Overview

A traditional hash table storing millions of IP addresses or URLs would require gigabytes of RAM. This Bloom Filter leverages probabilistic hashing to verify the existence of an item in a massive dataset with **O(K) time complexity** while utilizing only a fraction of the memory.

This specific implementation is capable of inserting and verifying **1,000,000 items in under 1 second** using approximately 1.14 MB of RAM.

## 🏗️ Architectural Decisions

This project avoids high-level abstractions to prioritize bare-metal performance:

* **Stack-Allocated Bitset:** The core data structure is built on a compile-time `std::bitset<M>`. By determining the optimal array size at compile-time via C++ templates, the memory is tightly packed, avoids dynamic allocation overhead, and remains highly cache-friendly.
* **Kirsch-Mitzenmacher Optimization:** Standard Bloom Filters require *K* independent hash functions, which creates a heavy computational bottleneck. This engine implements the Kirsch-Mitzenmacher optimization (2006). It takes a single 64-bit hash from `std::hash` and uses bitwise shifting (`>> 32`) to cleanly slice it into two independent 32-bit integers. This simulates *K* independent hash functions with **O(1) hashing overhead**.
* **Strict Memory Types:** Utilizes `<cstdint>` (`uint64_t`, `uint32_t`) to guarantee exact bit widths across different CPU architectures.

## 📐 The Mathematics 

To store **N = 1,000,000** items with a target False Positive probability of **P = 0.01** (1%), the optimal array size (M) and number of hash functions (K) were mathematically derived:

* **Optimal Array Size (M):** `M = -(N * ln(P)) / (ln(2)^2) ≈ 9,585,058 bits`
* **Optimal Hashes (K):** `K = (M / N) * ln(2) ≈ 7 hashes`

## ⚡ Benchmarks

Benchmarks were executed using 2,000,000 synthetic, randomly generated IPv4 addresses. To ensure strict integrity, the PRNG was seeded independently for the insertion set and the test set, preventing artificial 100% True Positive overlaps and accurately measuring the collision rate.
**Hardware:** Intel i5 12th generation 
**Compiler:** `g++ -O3`
**Results:**
```text
Generating datasets...
Inserted 1000000 items in 0.896628 seconds.
Checked 1000000 items in 0.798133 seconds.
False Positives: 10400 out of 1000000
Actual False Positive Rate: 1.04%
```

## 🛠️ Getting Started
Prerequisites
A C++11 (or higher) compatible compiler (GCC, Clang, MSVC).

***
Compilation & Execution
Because the filter relies heavily on template metaprogramming and bitwise logic, it is highly recommended to compile with the -O3 optimization flag to achieve maximum throughput:

g++ -O3 main.cpp -o bloom_filter
./bloom_filter

