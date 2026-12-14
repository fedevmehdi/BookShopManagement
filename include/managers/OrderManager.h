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
        if (!order.isValid() || searchOrder(order.getOrderId()) != nullptr) {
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
        return insertOrder(order);
    }

    bool restoreOrder(const Order& order) {
        // An existing order can belong to a customer who has since been deactivated.
        return customers.searchCustomer(order.getCustomerId()) != nullptr && insertOrder(order);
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

    const Order* firstPendingOrder() const {
        const QueueNode<Order>* node = orders.front;
        while (node != nullptr) {
            if (node->data.isPending()) {
                return &node->data;
            }
            node = node->next;
        }
        return nullptr;
    }

    template <typename Visitor>
    void forEachOrder(Visitor visit) const {
        const QueueNode<Order>* node = orders.front;
        while (node != nullptr) {
            visit(node->data);
            node = node->next;
        }
    }

    void displayAll() const {
        if (orders.front == nullptr) {
            std::cout << "No orders to display.\n";
            return;
        }

        forEachOrder([](const Order& order) {
            order.display();
            std::cout << '\n';
        });
    }

    int processPendingOrders(TransactionManager& transactions, const std::string& saleDate, int employeeId = 0);
};
