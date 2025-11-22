#pragma once
#include <cstdint>

namespace lob {
using price_t = uint64_t;
using qty_t = uint64_t;
using order_id_t = uint64_t;
using ns_t = uint64_t;

enum class Side : uint8_t {
    BUY = 0,
    SELL = 1
};

} // namespace lob
