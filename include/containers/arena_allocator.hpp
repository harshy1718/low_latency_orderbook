#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
#include <new>
#include <cassert>
#include <atomic>

namespace lob {

// Simple contiguous arena + free-list. Not thread-safe (use per-thread arenas for concurrency).
template<typename T>
class ArenaAllocator {
public:
    explicit ArenaAllocator(size_t capacity = 1<<20) {
        reserve(capacity);
    }

    ~ArenaAllocator() {
        clear();
    }

    void reserve(size_t n) {
        if (n <= capacity) return;
        // allocate a single big block of T objects
        buffer = (T*)::operator new[](n * sizeof(T));
        capacity = n;
        // initialize free stack
        free_indices.reserve(n);
        for (size_t i = 0; i < n; ++i) free_indices.push_back(n - 1 - i); // LIFO for cache friendliness
    }

    template<typename... Args>
    T* allocate(Args&&... args) {
        if (free_indices.empty()) {
            // grow by factor 1.5
            size_t newcap = std::max<size_t>(capacity * 3 / 2, capacity + 1);
            // allocate new buffer and move objects? Simpler: abort for starter or allocate new block (complex).
            // For now, fall back to operator new (rare) to avoid crash.
            T* p = (T*)::operator new(sizeof(T));
            return new (p) T(std::forward<Args>(args)...);
        }
        size_t idx = free_indices.back();
        free_indices.pop_back();
        T* p = buffer + idx;
        return new (p) T(std::forward<Args>(args)...);
    }

    void deallocate(T* p) {
        if (!p) return;
        // compute index
        uintptr_t offset = (uintptr_t)p - (uintptr_t)buffer;
        size_t idx = offset / sizeof(T);
        // call destructor explicitly
        p->~T();
        free_indices.push_back(idx);
    }

    void clear() {
        if (buffer) {
            // destruct live objects? we assume all deallocated
            ::operator delete[](buffer);
            buffer = nullptr;
            capacity = 0;
            free_indices.clear();
        }
    }

    size_t available() const { return free_indices.size(); }
    size_t cap() const { return capacity; }

private:
    T* buffer = nullptr;
    size_t capacity = 0;
    std::vector<size_t> free_indices;
};

} // namespace lob
