#pragma once
#include "../common/types.hpp"
#include <iostream>

namespace lob {

struct TradeEvent {
    order_id_t taker_order_id;
    order_id_t maker_order_id;
    price_t price;
    qty_t quantity;
    ns_t timestamp;
};

inline std::ostream& operator<<(std::ostream& os, const TradeEvent& t) {
    os << "TRADE taker=" << t.taker_order_id << " maker=" << t.maker_order_id
       << " qty=" << t.quantity << " @ price=" << t.price << " ts=" << t.timestamp;
    return os;
}

} // namespace lob
