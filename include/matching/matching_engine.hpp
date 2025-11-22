#pragma once
#include <functional>
#include "../matching/limit_order_book.hpp"
#include "trade_event.hpp"
#include "order_events.hpp"

namespace lob {

class MatchingEngine {
public:
    MatchingEngine() = default;

    // event handler: on each order event, a trade callback is provided
    void on_order_event(const OrderEvent& ev, std::function<void(const TradeEvent&)> trade_cb) {
        if (ev.type == OrderEvent::Type::NEW) {
            lob_book.on_new(ev, trade_cb);
        } else if (ev.type == OrderEvent::Type::CANCEL) {
            lob_book.on_cancel(ev.order_id);
        } else if (ev.type == OrderEvent::Type::MODIFY) {
            lob_book.on_modify(ev, trade_cb);
        }
    }

    void flush(std::function<void(const TradeEvent&)> trade_cb) {
        lob_book.flush(trade_cb);
    }

    bool top_of_book(Side side, price_t &price_out) const {
        return lob_book.top_of_book(side, price_out);
    }

private:
    LimitOrderBook lob_book;
};

} // namespace lob
