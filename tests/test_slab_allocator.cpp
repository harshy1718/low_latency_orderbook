#include <iostream>

#include "containers/slab_allocator.hpp"
#include "containers/order.hpp"

using namespace lob;

int main() {
    std::cout << "Running test_slab_allocator...\n";

    SlabAllocator<Order> alloc(16);

    Order* o1 = alloc.allocate();
    Order* o2 = alloc.allocate();

    o1->order_id = 10;
    o2->order_id = 20;

    alloc.deallocate(o2);

    Order* o3 = alloc.allocate();
    assert(o3 != nullptr);

    assert(o1->order_id == 10);

    alloc.deallocate(o1);
    alloc.deallocate(o3);

    std::cout << "PASS: test_slab_allocator\n";
    return 0;
}
