#include <iostream>
#include <vector>
#include <cassert>

#include "matching/matching_engine.hpp"
#include "matching/order_events.hpp"
#include "matching/trade_event.hpp"
#include "common/timestamp.hpp"

using namespace lob;

int main() {
    std::cout << "Running test_matching...\n";

    MatchingEngine engine;
    std::vector<TradeEvent> trades;

    auto trade_cb = [&](const TradeEvent& t) {
        trades.push_back(t);
    };

    auto send_new = [&](order_id_t id, Side side, price_t price, qty_t qty) {
        OrderEvent ev;
        ev.type = OrderEvent::Type::NEW;
        ev.order_id = id;
        ev.side = side;
        ev.price = price;
        ev.quantity = qty;
        ev.timestamp = timestamp::now_ns();
        engine.on_order_event(ev, trade_cb);
    };

    auto send_cancel = [&](order_id_t id) {
        OrderEvent ev;
        ev.type = OrderEvent::Type::CANCEL;
        ev.order_id = id;
        ev.timestamp = timestamp::now_ns();
        engine.on_order_event(ev, trade_cb);
    };

    // Maker sell
    send_new(1, Side::SELL, 100, 10);

    // Taker buy crossing
    send_new(2, Side::BUY, 105, 7);

    engine.flush(trade_cb);

    assert(!trades.empty());

    bool found = false;
    for (auto &t : trades) {
        if (t.price == 100 && t.quantity == 7 &&
            t.taker_order_id == 2 && t.maker_order_id == 1) {
            found = true;
            break;
        }
    }

    assert(found);

    send_cancel(1);
    engine.flush(trade_cb);

    std::cout << "PASS: test_matching\n";
    return 0;
}
