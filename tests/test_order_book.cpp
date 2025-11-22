#include <iostream>
#include <cassert>

#include "matching/matching_engine.hpp"
#include "matching/order_events.hpp"
#include "common/timestamp.hpp"

using namespace lob;

int main() {
    std::cout << "Running test_order_book_tob...\n";

    MatchingEngine engine;

    auto send_new = [&](order_id_t id, Side side, price_t price, qty_t qty) {
        OrderEvent ev;
        ev.type = OrderEvent::Type::NEW;
        ev.order_id = id;
        ev.side = side;
        ev.price = price;
        ev.quantity = qty;
        ev.timestamp = timestamp::now_ns();
        engine.on_order_event(ev, [](auto const&) {});
    };

    price_t out;

    send_new(1, Side::BUY, 100, 5);
    send_new(2, Side::BUY, 101, 3);
    send_new(3, Side::SELL, 105, 4);
    send_new(4, Side::SELL, 103, 6);

    assert(engine.top_of_book(Side::BUY, out) && out == 101);
    assert(engine.top_of_book(Side::SELL, out) && out == 103);

    std::cout << "PASS: test_order_book_tob\n";
    return 0;
}
