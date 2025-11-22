#include <iostream>
#include <cassert>

#include "containers/order_id_map.hpp"
#include "containers/order.hpp"

using namespace lob;

int main() {
    std::cout << "Running test_order_id_map...\n";

    OrderIdMap map(16);

    Order* o1 = new Order(1, 100, 10, Side::BUY, 1);
    Order* o2 = new Order(2, 101, 20, Side::SELL, 2);

    map.put(1, o1);
    map.put(2, o2);

    assert(map.count() == 2);
    assert(map.get(1) == o1);
    assert(map.get(2) == o2);
    assert(map.get(999) == nullptr);

    map.remove(1);
    assert(map.get(1) == nullptr);
    assert(map.count() == 1);

    delete o1;
    delete o2;

    std::cout << "PASS: test_order_id_map\n";
    return 0;
}
