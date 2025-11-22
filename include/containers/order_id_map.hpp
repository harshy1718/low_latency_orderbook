#pragma once
#include <vector>
#include <cstdint>
#include <limits>
#include <cassert>
#include <optional>
#include "../common/types.hpp"
#include "order.hpp"

namespace lob {

class OrderIdMap {
public:
    explicit OrderIdMap(size_t cap = 1 << 20) {
        // ensure power of two
        capacity = 1;
        while (capacity < cap) capacity <<= 1;
        keys.assign(capacity, empty_key);
        vals.assign(capacity, nullptr);
        used = 0;
    }

    void put(order_id_t id, Order* o) {
        size_t idx = probe_for_put(id);
        if (keys[idx] == empty_key || keys[idx] == tombstone_key) {
            keys[idx] = id;
            vals[idx] = o;
            ++used;
            // TODO: resize if load factor too high
        } else {
            vals[idx] = o; // overwrite existing
        }
    }

    Order* get(order_id_t id) const {
        size_t idx = probe_for_get(id);
        if (idx == npos) return nullptr;
        return vals[idx];
    }

    void remove(order_id_t id) {
        size_t idx = probe_for_get(id);
        if (idx == npos) return;
        keys[idx] = tombstone_key;
        vals[idx] = nullptr;
        --used;
    }

    size_t count() const { return used; }
    size_t cap() const { return capacity; }

private:
    static constexpr order_id_t empty_key = 0ULL;
    static constexpr order_id_t tombstone_key = std::numeric_limits<order_id_t>::max();
    static constexpr size_t npos = size_t(-1);

    size_t capacity;
    std::vector<order_id_t> keys;
    std::vector<Order*> vals;
    size_t used;

    static inline size_t hash(order_id_t x) {
        // splitmix64
        uint64_t z = (uint64_t)x + 0x9e3779b97f4a7c15ULL;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        z = z ^ (z >> 31);
        return (size_t)z;
    }

    size_t probe_for_put(order_id_t id) const {
        size_t idx = hash(id) & (capacity - 1);
        size_t first_tomb = npos;
        while (true) {
            if (keys[idx] == empty_key) {
                return (first_tomb != npos) ? first_tomb : idx;
            }
            if (keys[idx] == id) return idx;
            if (keys[idx] == tombstone_key && first_tomb == npos) first_tomb = idx;
            idx = (idx + 1) & (capacity - 1);
        }
    }

    size_t probe_for_get(order_id_t id) const {
        size_t idx = hash(id) & (capacity - 1);
        size_t start = idx;
        while (true) {
            if (keys[idx] == empty_key) return npos;
            if (keys[idx] == id) return idx;
            idx = (idx + 1) & (capacity - 1);
            if (idx == start) return npos;
        }
    }
};

} // namespace lob
