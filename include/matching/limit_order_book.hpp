#pragma once
#include <map>
#include <vector>
#include <functional>
#include "../containers/order.hpp"
#include "../containers/price_level.hpp"
#include "../containers/order_id_map.hpp"
#include "../containers/arena_allocator.hpp"
#include "../containers/slab_allocator.hpp"
#include "trade_event.hpp"
#include "order_events.hpp"

namespace lob {

class LimitOrderBook {
public:
    LimitOrderBook(size_t max_orders = 1 << 20);

    ~LimitOrderBook();

    // Process a new order: returns trades by invoking callback
    void on_new(OrderEvent const& ev, std::function<void(const TradeEvent&)> trade_cb);

    // Cancel an existing order id
    void on_cancel(order_id_t id);

    // Modify: change price/qty (simple implementation: cancel + new)
    void on_modify(OrderEvent const& ev, std::function<void(const TradeEvent&)> trade_cb);

    // flush any pending (for this simple single-threaded version nothing special)
    void flush(std::function<void(const TradeEvent&)> trade_cb);

    // retrieve top-of-book
    bool top_of_book(Side side, price_t &price_out) const;

private:
    // price -> pricelevel mapping
    // For performance we'd use custom tree/array. For this starter we use std::map with custom ordering.
    struct DescComp {
        bool operator()(const price_t& a, const price_t& b) const { return a > b; } // bids descending
    };

    std::map<price_t, PriceLevel, DescComp> bids;
    std::map<price_t, PriceLevel> asks; // asks ascending

    SlabAllocator<Order> allocator;
    OrderIdMap id_map;

    // helpers
    void match_against_book(Order* taker, std::function<void(const TradeEvent&)> trade_cb);
    PriceLevel* get_price_level(Side side, price_t price);
    void remove_price_level_if_empty(Side side, price_t price);
};

} // namespace lob
