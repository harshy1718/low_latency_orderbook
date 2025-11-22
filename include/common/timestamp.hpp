#pragma once
#include <chrono>
#include <cstdint>

namespace lob {
namespace timestamp {

inline uint64_t now_ns() {
    using namespace std::chrono;
    return (uint64_t)duration_cast<nanoseconds>(high_resolution_clock::now().time_since_epoch()).count();
}

} // namespace timestamp
} // namespace lob
