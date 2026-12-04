/*
 * Phase: 6 - Orders and Transactions
 *
 * Order Manager Contract
 * Responsibilities:
 * - Create, update, cancel, search, and display orders.
 * - Maintain pending orders in the FIFO Queue.
 * - Process orders only while stock and status rules permit.
 * - Stop at the front order if it cannot be fulfilled in full.
 */

#pragma once
#include "../entities/Order.h"

class OrderManager {
private:
    bool insertOrder(const Order& order);
    bool applyOrderUpdate(Order& existing, const Order& updated);

public:
    bool createOrder(const Order& order) {
        if (!order.isValid() || searchOrder(order.getOrderId()) != nullptr) {
            return false;
        }

        return insertOrder(order);
    }

    bool updateOrder(int orderId, const Order& updated) {
        Order* existing = searchOrder(orderId);
        if (existing == nullptr || !updated.isValid()) {
            return false;
        }
        if (updated.getOrderId() != orderId) {
            return false;
        }

        return applyOrderUpdate(*existing, updated);
    }

    bool cancelOrder(int orderId);
    Order* searchOrder(int orderId);
    void displayAll() const;
};
