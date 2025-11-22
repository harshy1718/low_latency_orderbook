#pragma once
#include <iostream>
#include <mutex>
#include "../matching/trade_event.hpp"

// Define ENABLE_LOGGING to allow printing trade events in runtime.
// For microbenchmarks keep it undefined to remove logging overhead.
// #define ENABLE_LOGGING

namespace lob {

class NullLogger {
public:
    inline void log_trade(const TradeEvent&) noexcept {}
};

#ifdef ENABLE_LOGGING
class Logger {
public:
    Logger() = default;
    void log_trade(const TradeEvent& t) {
        std::lock_guard<std::mutex> g(mutex);
        std::cout << t << '\n';
    }
private:
    std::mutex mutex;
};
#endif

} // namespace lob
