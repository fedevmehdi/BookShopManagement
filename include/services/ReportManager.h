/*
 * Phase: 8 - Reports, Testing, and Submission
 *
 * Report Manager Contract
 * Responsibilities:
 * - Print system totals, low stock, and pending orders using the managers' data.
 */

#pragma once

#include <iostream>

#include "System.h"

class ReportManager {
private:
    const System& system;

public:
    explicit ReportManager(const System& system) : system(system) {}

    void displaySummary() const {
        int pending = 0;
        int completed = 0;
        int cancelled = 0;
        system.orders.forEachOrder([&pending, &completed, &cancelled](const Order& order) {
            switch (order.getStatus()) {
                case OrderStatus::Pending: ++pending; break;
                case OrderStatus::Completed: ++completed; break;
                case OrderStatus::Cancelled: ++cancelled; break;
            }
        });

        std::cout << "\nSystem summary\n"
                  << "Books: " << system.books.getBooks().getSize() << '\n'
                  << "Customers: " << system.customers.getCount() << '\n'
                  << "Suppliers: " << system.suppliers.getCount() << '\n'
                  << "Employees: " << system.employees.getCount() << '\n'
                  << "Orders: " << pending + completed + cancelled << '\n'
                  << "  Pending: " << pending << '\n'
                  << "  Completed: " << completed << '\n'
                  << "  Cancelled: " << cancelled << '\n'
                  << "Transactions: " << system.transactions.getCount() << '\n';
    }

    void displayLowStock(int threshold) const {
        bool found = false;
        system.books.getBooks().forEach([threshold, &found](const Book& book) {
            const int stock = book.getStockQuantity();
            if (book.isActive() && stock <= threshold) {
                std::cout << book.getBookId() << " | " << book.getTitle()
                            << " | Stock: " << stock << '\n';
                found = true;
            }
        });
        if (!found) {
            std::cout << "No active books at or below that stock level.\n";
        }
    }

    void displayPendingOrders() const {
        bool found = false;
        system.orders.forEachOrder([&found](const Order& order) {
            if (order.isPending()) {
                order.display();
                std::cout << '\n';
                found = true;
            }
        });
        if (!found) {
            std::cout << "No pending orders.\n";
        }
    }
};
