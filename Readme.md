# Ultra-Low-Latency Limit Order Book & Matching Engine (C++20)

A high-performance, cache-efficient Limit Order Book (LOB) and Matching Engine implemented in C++20, designed with low-latency trading system principles used in HFT firms such as Jane Street, HRT, Jump, Citadel, XTX, and Optiver.

This project focuses on building a deterministic, memory-efficient, allocation-free execution path for real-time order processing, supporting **NEW**, **CANCEL**, and **MODIFY** events with microsecond-level precision.

---

## 🚀 Features

### ⚡ Ultra-Low-Latency Architecture

* Intrusive linked-list structures for **O(1)** per-price FIFO operations.
* Packed structs with careful memory layout to minimize cache misses and branch mispredictions.
* Completely allocation-free hot path via custom slab & arena allocators.

### 🧠 Deterministic Matching Logic

* Fully deterministic, unit-tested processing of marketable + non-marketable orders.
* FIFO ordering preserved per price level.
* Top-of-book (best bid/ask) queries in **O(1)** time.

### 📦 Custom Memory Management

* **SlabAllocator** for high-frequency `Order` allocation.
* **ArenaAllocator** for contiguous, large-batch object storage.
* **OrderIdMap** (open addressing hash table) providing constant-time order lookups.

### 🧪 Complete Test Suite

* Matching tests
* Price level FIFO tests
* Order ID hash-map tests
* Slab allocator correctness tests
* Top-of-book consistency tests

All tests pass under GCC/MSVC/Clang with VS Code + CMake.

---

## 📊 System Architecture

### 📌 High-Level Flow (Diagram)

```mermaid
graph TD;
    ME[MatchingEngine] -->|processes| EV[Order Events];
    EV --> LOB[LimitOrderBook];
    LOB -->|manages| PL[Price Levels];
    PL --> BIDS[Bids];
    PL --> ASKS[Asks];
```

---

## 📐 Data Structures

### `Order`

* 64-byte aligned, cache-friendly struct.
* Intrusive `next`/`prev` pointers for FIFO queues.
* Side, price, quantity, timestamp packed for branch locality.

### `PriceLevel`

* Intrusive FIFO queue of `Order*`.
* O(1) insert/remove from head or tail.
* Maintains aggregate quantity for faster crossing checks.

### `OrderIdMap`

* Open addressing hash table for constant-time ID lookup.
* Supports up to **1M+ active orders**.

### `SlabAllocator<Order>`

* Pre-allocates slabs of `Order` objects.
* Eliminates heap allocation in hot path.
* Provides stable pointer identity.

---

## 🛠️ Build Instructions (VS Code + CMake)

### **Configure**

```
cmake -B build
```

### **Build**

```
cmake --build build -j8
```

### **Run the engine**

```
./build/lob_engine data/sample_orders.csv
```

### **Run all tests**

```
cd build
ctest --output-on-failure
```

### **Run individual tests**

```
./build/test_matching
./build/test_price_level
./build/test_order_id_map
./build/test_slab_allocator
./build/test_order_book_tob
```

---

## 📂 Project Structure

```
├── include/
│   ├── containers/
│   │   ├── order.hpp
│   │   ├── price_level.hpp
│   │   ├── slab_allocator.hpp
│   │   ├── arena_allocator.hpp
│   │   └── order_id_map.hpp
│   ├── matching/
│   │   ├── limit_order_book.hpp
│   │   ├── matching_engine.hpp
│   │   └── trade_event.hpp
│   ├── common/
│   │   ├── types.hpp
│   │   └── timestamp.hpp
├── src/
│   └── (LOB implementation .cpp files)
├── tests/
│   └── *.cpp (unit tests)
├── data/
│   └── sample_orders.csv
├── main.cpp
└── CMakeLists.txt
```

---

## 📈 Example Output

```
Finished processing orders.
Processed: 1000000 orders in 0.34 s.
Throughput: 2.94M ops/s
```

---

## 🧰 Tech Stack

**C++20**, Custom Allocators, Intrusive Data Structures, Hash Maps, CMake, GCC/Clang/MSVC, VS Code, Unit Testing (CTest), Low-Latency Benchmarking.

