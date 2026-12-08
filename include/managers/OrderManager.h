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
#include "../data_structures/Queue.h"
#include "../entities/Order.h"
#include "CustomerManager.h"

class TransactionManager;

class OrderManager {
private:
    Queue<Order> orders;
    CustomerManager& customers;

    bool insertOrder(const Order& order) {
        if (!order.isValid()) {
            return false;
        }
        orders.enqueue(order);
        return true;
    }

    bool applyOrderUpdate(Order& existing, const Order& updated) {
        if (!updated.isValid() ||
            updated.getCustomerId() != existing.getCustomerId() ||
            updated.getStatus() != existing.getStatus()) {
            return false;
        }

        existing = updated;
        return true;
    }

public:
    explicit OrderManager(CustomerManager& customers)
        : customers(customers) {}

    bool createOrder(const Order& order) {
        const Customer* customer = customers.searchCustomer(order.getCustomerId());
        if (customer == nullptr || !customer->getActive()) {
            return false;
        }
        if (!order.isValid() || searchOrder(order.getOrderId()) != nullptr) {
            return false;
        }

        return insertOrder(order);
    }

    bool updateOrder(int orderId, const Order& updated) {
        Order* existing = searchOrder(orderId);
        if (existing == nullptr || updated.getOrderId() != orderId) {
            return false;
        }

        return applyOrderUpdate(*existing, updated);
    }

    bool cancelOrder(int orderId) {
        Order* existing = searchOrder(orderId);
        if(existing == nullptr) return false;
        else return existing->markCancelled();
    }

    Order* searchOrder(const int orderId) {
        return orders.findIf([&orderId](const Order& order) {
            return order.getOrderId() == orderId;
        });
    }

    bool hasPendingOrderForBook(int bookId) const {
        const QueueNode<Order>* current = orders.front;
        while (current != nullptr) {
            if (current->data.getBookId() == bookId && current->data.isPending()) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void displayAll() const {
        const QueueNode<Order>* current = orders.front;
        if (current == nullptr) {
            std::cout << "No orders to display.\n";
            return;
        }

        while (current != nullptr) {
            current->data.display();
            std::cout << '\n';
            current = current->next;
        }
    }

    int processPendingOrders(TransactionManager& transactions, const std::string& saleDate, int employeeId = 0);
};
