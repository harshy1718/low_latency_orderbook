#include <iostream>
#include <cassert>

#include "containers/price_level.hpp"
#include "containers/order.hpp"

using namespace lob;

int main() {
    std::cout << "Running test_price_level...\n";

    PriceLevel pl(100);

    Order* o1 = new Order(1, 100, 10, Side::BUY, 1);
    Order* o2 = new Order(2, 100, 5,  Side::BUY, 2);
    Order* o3 = new Order(3, 100, 7,  Side::BUY, 3);

    pl.push_back(o1);
    pl.push_back(o2);
    pl.push_back(o3);

    assert(pl.get_price() == 100);
    assert(pl.total_quantity() == 22);
    assert(pl.get_head() == o1);
    assert(pl.get_tail() == o3);

    pl.remove(o2);
    assert(pl.total_quantity() == 17);

    pl.pop_front();
    assert(pl.get_head() == o3);

    pl.pop_front();
    assert(pl.empty());

    delete o1;
    delete o2;
    delete o3;

    std::cout << "PASS: test_price_level\n";
    return 0;
}
