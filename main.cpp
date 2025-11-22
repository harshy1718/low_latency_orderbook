// main.cpp
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <chrono>
#include "matching/matching_engine.hpp"
#include "common/timestamp.hpp"
#include "utils/logger.hpp"

using namespace lob;

int main(int argc, char** argv) {
    std::string infile = "data/sample_orders.csv";
    if (argc > 1) infile = argv[1];

    // Use Release-optimized engine object
    MatchingEngine engine;
    // Lightweight logger - disable real-time console logging in hot path
#ifdef ENABLE_LOGGING
    Logger logger;
#else
    NullLogger logger;
#endif

    std::ifstream in(infile);
    if (!in) {
        std::cerr << "Failed to open " << infile << "\n";
        return 1;
    }

    auto start = std::chrono::high_resolution_clock::now();
    uint64_t processed = 0;

    // CSV format:
    // NEW,order_id,B/S,price,qty
    // CANCEL,order_id
    // MODIFY,order_id,price,qty
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::stringstream ss(line);
        std::string type;
        std::getline(ss, type, ',');
        if (type == "NEW") {
            order_id_t id; char sidec; price_t price; qty_t qty;
            ss >> id; ss.ignore(1); ss >> sidec; ss.ignore(1); ss >> price; ss.ignore(1); ss >> qty;
            OrderEvent ev;
            ev.type = OrderEvent::Type::NEW;
            ev.order_id = id;
            ev.side = (sidec == 'B' ? Side::BUY : Side::SELL);
            ev.price = price;
            ev.quantity = qty;
            ev.timestamp = timestamp::now_ns();
            engine.on_order_event(ev, [&logger](const TradeEvent& t) {
#ifdef ENABLE_LOGGING
                logger.log_trade(t);
#endif
            });
            ++processed;
        } else if (type == "CANCEL") {
            order_id_t id;
            ss >> id;
            OrderEvent ev;
            ev.type = OrderEvent::Type::CANCEL;
            ev.order_id = id;
            ev.timestamp = timestamp::now_ns();
            engine.on_order_event(ev, [&logger](const TradeEvent& t) {
#ifdef ENABLE_LOGGING
                logger.log_trade(t);
#endif
            });
            ++processed;
        } else if (type == "MODIFY") {
            order_id_t id; price_t price; qty_t qty;
            ss >> id; ss.ignore(1); ss >> price; ss.ignore(1); ss >> qty;
            OrderEvent ev;
            ev.type = OrderEvent::Type::MODIFY;
            ev.order_id = id;
            ev.price = price;
            ev.quantity = qty;
            ev.timestamp = timestamp::now_ns();
            engine.on_order_event(ev, [&logger](const TradeEvent& t) {
#ifdef ENABLE_LOGGING
                logger.log_trade(t);
#endif
            });
            ++processed;
        } else {
            // ignore unknown
        }
    }

    engine.flush([&logger](const TradeEvent& t){
#ifdef ENABLE_LOGGING
        logger.log_trade(t);
#endif
    });

    auto end = std::chrono::high_resolution_clock::now();
    double seconds = std::chrono::duration<double>(end - start).count();
    std::cout << "Finished processing orders.\n";
    std::cout << "Processed: " << processed << " orders in " << seconds << " s. "
              << "Throughput: " << (processed / seconds) << " ops/s\n";

    return 0;
}
