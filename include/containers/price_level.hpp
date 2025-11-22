#pragma once
#include <cstddef>
#include "order.hpp"
#include "../common/types.hpp"

namespace lob {

// Simple intrusive FIFO queue for orders at same price
class PriceLevel {
public:
    PriceLevel(price_t p = 0) : price(p), head(nullptr), tail(nullptr), total_qty(0) {}

    void push_back(Order* o) {
        o->next = nullptr;
        o->prev = tail;
        if (tail) tail->next = o;
        tail = o;
        if (!head) head = o;
        total_qty += o->quantity;
        o->price_level_ptr = this;
    }

    void pop_front() {
        if (!head) return;
        Order* o = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        total_qty -= o->quantity;
        o->next = o->prev = nullptr;
        o->price_level_ptr = nullptr;
    }

    // remove arbitrary order (intrusive)
    void remove(Order* o) {
        if (!o) return;
        if (o->prev) o->prev->next = o->next;
        else head = o->next;
        if (o->next) o->next->prev = o->prev;
        else tail = o->prev;
        total_qty -= o->quantity;
        o->next = o->prev = nullptr;
        o->price_level_ptr = nullptr;
    }

    bool empty() const { return head == nullptr; }
    price_t get_price() const { return price; }
    Order* get_head() const { return head; }
    Order* get_tail() const { return tail; }
    qty_t total_quantity() const { return total_qty; }

private:
    price_t price;
    Order* head;
    Order* tail;
    qty_t total_qty;
};

} // namespace lob
