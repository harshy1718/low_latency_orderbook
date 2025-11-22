#pragma once
#include "../common/types.hpp"
#include <cstdint>
#include <cstddef>

namespace lob {

// Put hot fields first; pack tightly. Align to 32 bytes for cache-line friendliness if desired.
struct alignas(16) Order {
    order_id_t order_id;
    price_t price;
    qty_t quantity;
    Side side : 8;
    // padding auto
    ns_t timestamp;

    // Intrusive pointers for price level FIFO (raw pointers)
    Order* next;
    Order* prev;

    // pointer to price level (or index)
    void* price_level_ptr;

    // Constructor
    Order(order_id_t id=0, price_t p=0, qty_t q=0, Side s=Side::BUY, ns_t ts=0)
      : order_id(id), price(p), quantity(q), side(s), timestamp(ts), next(nullptr), prev(nullptr), price_level_ptr(nullptr) {}
};

static_assert(sizeof(Order) <= 64, "Order should be small for cache efficiency");

} // namespace lob
