#pragma once
#include "../common/types.hpp"
#include "../containers/order.hpp"

namespace lob {

struct OrderEvent {
    enum class Type : uint8_t { NEW, CANCEL, MODIFY };
    Type type;
    order_id_t order_id;
    Side side;
    price_t price;
    qty_t quantity;
    ns_t timestamp;
};

} // namespace lob
