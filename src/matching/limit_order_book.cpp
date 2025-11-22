#include "matching/limit_order_book.hpp"
#include "common/timestamp.hpp"
#include <cassert>

namespace lob {

LimitOrderBook::LimitOrderBook(size_t max_orders)
: allocator(max_orders), id_map(max_orders * 2) {
}

LimitOrderBook::~LimitOrderBook() {
    allocator.clear();
}

PriceLevel* LimitOrderBook::get_price_level(Side side, price_t price) {
    if (side == Side::BUY) {
        auto it = bids.find(price);
        if (it == bids.end()) {
            auto res = bids.emplace(price, PriceLevel(price));
            return &res.first->second;
        } else return &it->second;
    } else {
        auto it = asks.find(price);
        if (it == asks.end()) {
            auto res = asks.emplace(price, PriceLevel(price));
            return &res.first->second;
        } else return &it->second;
    }
}

void LimitOrderBook::remove_price_level_if_empty(Side side, price_t price) {
    if (side == Side::BUY) {
        auto it = bids.find(price);
        if (it != bids.end() && it->second.empty()) bids.erase(it);
    } else {
        auto it = asks.find(price);
        if (it != asks.end() && it->second.empty()) asks.erase(it);
    }
}

void LimitOrderBook::on_new(OrderEvent const& ev, std::function<void(const TradeEvent&)> trade_cb) {
    // allocate order
    Order* o = allocator.allocate();
    o->order_id = ev.order_id;
    o->price = ev.price;
    o->quantity = ev.quantity;
    o->side = ev.side;
    o->timestamp = ev.timestamp;
    o->next = o->prev = nullptr;
    o->price_level_ptr = nullptr;

    // Insert into id map
    id_map.put(o->order_id, o);

    // If crosses book, match
    match_against_book(o, trade_cb);

    // If there is still quantity > 0, insert into price level
    if (o->quantity > 0) {
        PriceLevel* pl = get_price_level(o->side, o->price);
        pl->push_back(o);
    } else {
        // fully filled -> deallocate and remove from id_map
        id_map.remove(o->order_id);
        allocator.deallocate(o);
    }
}

void LimitOrderBook::match_against_book(Order* taker, std::function<void(const TradeEvent&)> trade_cb) {
    // Determine opposing side
    if (taker->side == Side::BUY) {
        // match against asks: lowest price first
        while (taker->quantity > 0 && !asks.empty()) {
            auto it = asks.begin(); // lowest ask
            PriceLevel &pl = it->second;
            if (taker->price < pl.get_price()) break; // can't cross
            Order* maker = pl.get_head();
            if (!maker) {
                // empty, remove
                asks.erase(it);
                continue;
            }
            qty_t traded = std::min(taker->quantity, maker->quantity);
            // emit trade
            TradeEvent t;
            t.taker_order_id = taker->order_id;
            t.maker_order_id = maker->order_id;
            t.price = maker->price; // price-time priority: trade at maker price
            t.quantity = traded;
            t.timestamp = timestamp::now_ns();
            trade_cb(t);

            // update quantities
            taker->quantity -= traded;
            maker->quantity -= traded;

            if (maker->quantity == 0) {
                pl.pop_front();
                id_map.remove(maker->order_id);
                allocator.deallocate(maker);
            }
            remove_price_level_if_empty(Side::SELL, pl.get_price());
        }
    } else {
        // SELL: match against bids highest first
        while (taker->quantity > 0 && !bids.empty()) {
            auto it = bids.begin(); // highest bid because DescComp orders descending
            PriceLevel &pl = it->second;
            if (taker->price > pl.get_price()) break; // can't cross
            Order* maker = pl.get_head();
            if (!maker) {
                bids.erase(it);
                continue;
            }
            qty_t traded = std::min(taker->quantity, maker->quantity);
            TradeEvent t;
            t.taker_order_id = taker->order_id;
            t.maker_order_id = maker->order_id;
            t.price = maker->price;
            t.quantity = traded;
            t.timestamp = timestamp::now_ns();
            trade_cb(t);

            taker->quantity -= traded;
            maker->quantity -= traded;

            if (maker->quantity == 0) {
                pl.pop_front();
                id_map.remove(maker->order_id);
                allocator.deallocate(maker);
            }
            remove_price_level_if_empty(Side::BUY, pl.get_price());
        }
    }
}

void LimitOrderBook::on_cancel(order_id_t id) {
    Order* o = id_map.get(id);
    if (!o) return;
    // remove from price level
    if (o->price_level_ptr) {
        PriceLevel* pl = reinterpret_cast<PriceLevel*>(o->price_level_ptr);
        pl->remove(o);
        remove_price_level_if_empty(o->side, pl->get_price());
    }
    id_map.remove(id);
    allocator.deallocate(o);
}

void LimitOrderBook::on_modify(OrderEvent const& ev, std::function<void(const TradeEvent&)> trade_cb) {
    // For simplicity: cancel old and insert new with same id
    Order* existing = id_map.get(ev.order_id);
    if (existing) {
        // capture existing order side to use for new
        Side side = existing->side;
        // cancel
        if (existing->price_level_ptr) {
            PriceLevel* pl = reinterpret_cast<PriceLevel*>(existing->price_level_ptr);
            pl->remove(existing);
            remove_price_level_if_empty(side, pl->get_price());
        }
        id_map.remove(ev.order_id);
        allocator.deallocate(existing);
    }

    // Insert new order with same id
    OrderEvent new_ev = ev;
    new_ev.type = OrderEvent::Type::NEW;
    // NOTE: timestamp updated
    new_ev.timestamp = timestamp::now_ns();
    on_new(new_ev, trade_cb);
}

void LimitOrderBook::flush(std::function<void(const TradeEvent&)> trade_cb) {
    // For this simple impl nothing buffered; left for further extension
    (void)trade_cb;
}

bool LimitOrderBook::top_of_book(Side side, price_t &price_out) const {
    if (side == Side::BUY) {
        if (bids.empty()) return false;
        price_out = bids.begin()->first;
        return true;
    } else {
        if (asks.empty()) return false;
        price_out = asks.begin()->first;
        return true;
    }
}

} // namespace lob
