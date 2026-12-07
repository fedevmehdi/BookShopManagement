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
    bool insertOrder(const Order& order) {
        // TODO Store a validated order.
        // Return whether the order was stored successfully.
        // Keep newly created pending orders in FIFO order.
    }
    bool applyOrderUpdate(Order& existing, const Order& updated) {
        // TODO Apply a validated update if the status rules allow it.
        // Keep the pending queue consistent and report success.
    }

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

    bool cancelOrder(int orderId) {
        // TODO Mark a pending order as cancelled so it cannot be fulfilled.
        // Return whether the order was cancelled.
    }
    Order* searchOrder(int orderId) {
        // TODO Find the order by ID. Return nullptr if the ID is missing.
    }
    void displayAll() const {
        // TODO Display all orders and their current statuses.
    }
};
