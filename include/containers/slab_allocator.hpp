#pragma once
#include <vector>
#include <cstddef>
#include <cstdint>
#include <cassert>

namespace lob {

template<typename T>
class SlabAllocator {
public:
    SlabAllocator(size_t capacity = 1<<20) { reserve(capacity); }
    ~SlabAllocator() { /* destructor */ }

    void reserve(size_t n) {
        pool.reserve(n);
        for (size_t i = pool.size(); i < n; ++i) {
            pool.push_back(new T());
            free_list.push_back(pool.back());
        }
    }

    T* allocate() {
        if (free_list.empty()) {
            // grow
            size_t grow = std::max<size_t>(1, pool.size() / 2);
            reserve(pool.size() + grow);
        }
        T* p = free_list.back();
        free_list.pop_back();
        return p;
    }

    void deallocate(T* p) {
        // reset pointers if necessary by caller
        free_list.push_back(p);
    }

    void clear() {
        for (T* p : pool) delete p;
        pool.clear();
        free_list.clear();
    }

private:
    std::vector<T*> pool;
    std::vector<T*> free_list;
};

} // namespace lob
