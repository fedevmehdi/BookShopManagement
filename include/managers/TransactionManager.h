/*
 * Phase: 6 - Orders and Transactions
 *
 * Transaction Manager Contract
 * Responsibilities:
 * - Record sales and restocking transactions.
 * - Validate stock availability before sales.
 * - Reduce/increase stock only after successful validation.
 * - Push completed transactions onto the Stack as newest-first history.
 * - Search history without permanently changing Stack order.
 */

#pragma once
#include "../data_structures/Stack.h"
#include "../entities/Order.h"
#include "../entities/Transaction.h"
#include "BookManager.h"
#include "CustomerManager.h"
#include "EmployeeManager.h"
#include "OrderManager.h"
#include "SupplierManager.h"

class TransactionManager {
private:
    BookManager& books;
    CustomerManager& customers;
    SupplierManager& suppliers;
    EmployeeManager& employees;
    Stack<Transaction> history;
    int highestTransactionId = 0;

    bool applyTransaction(const Transaction& transaction) {
        Book* book = books.searchByID(transaction.getBookId());
        if (book == nullptr || !book->isActive()) {
            return false;
        }

        if (transaction.getEmployeeId() != 0) {
            const Employee* employee = employees.searchEmployee(transaction.getEmployeeId());
            if (employee == nullptr || !employee->isActive()) {
                return false;
            }
        }

        const int quantity = transaction.getQuantity();
        const int currentStock = book->getStockQuantity();
        int newStock;
        if (transaction.getTransactionType() == "Sale") {
            if (customers.searchCustomer(transaction.getCustomerId()) == nullptr ||
                !book->hasStock(quantity)) {
                return false;
            }
            newStock = currentStock - quantity;
        } else {
            const Supplier* supplier = suppliers.searchSupplier(transaction.getSupplierId());
            if (supplier == nullptr || !supplier->isActive()) {
                return false;
            }
            newStock = currentStock + quantity;
        }

        history.push(transaction);
        book->setStockQuantity(newStock);
        return true;
    }

public:
    TransactionManager(BookManager& books, CustomerManager& customers,
        SupplierManager& suppliers, EmployeeManager& employees)
        : books(books), customers(customers), suppliers(suppliers), employees(employees) {}

    TransactionManager(const TransactionManager&) = delete;
    TransactionManager& operator=(const TransactionManager&) = delete;

    bool recordTransaction(const Transaction& transaction) {
        if (!transaction.isValid() || searchTransaction(transaction.getTransactionId()) != nullptr) {
            return false;
        }

        if (!applyTransaction(transaction)) {
            return false;
        }
        if (transaction.getTransactionId() > highestTransactionId) {
            highestTransactionId = transaction.getTransactionId();
        }
        return true;
    }

    bool recordOrderSale(const Order& order, const std::string& saleDate, int employeeId = 0) {
        const Book* book = books.searchByID(order.getBookId());
        if (book == nullptr || !order.canBeFulfilled(book->getStockQuantity()) ||
            highestTransactionId == INT_MAX) {
            return false;
        }

        const double unitPrice = book->getPrice();
        const double total = std::round(order.getQuantity() * unitPrice * 100) / 100;
        const Transaction sale(highestTransactionId + 1, "Sale", saleDate, order.getBookId(), order.getCustomerId(), 0, employeeId, order.getQuantity(), unitPrice, total, order.getOrderId());
        return recordTransaction(sale);
    }

    const Transaction* searchTransaction(int transactionId) const {
        return history.findIf([transactionId](const Transaction& transaction) {
            return transaction.getTransactionId() == transactionId;
        });
    }

    static void displayTransactionsByDate(const TransactionManager& manager, const std::string& date) {
        for (const StackNode<Transaction>* current = manager.history.top;
            current != nullptr; current = current->next) {
            if (current->data.getDate() == date) {
                current->data.display();
            }
        }
    }

    void displayHistory() const {
        for (const StackNode<Transaction>* current = history.top; current != nullptr; current = current->next) {
            current->data.display();
        }
    }
};

inline int OrderManager::processPendingOrders(TransactionManager& transactions, const std::string& saleDate,
                                             int employeeId) {
    int completed = 0;
    QueueNode<Order>* current = orders.front;
    while (current != nullptr) {
        Order& order = current->data;
        if (order.isPending()) {
            if (!transactions.recordOrderSale(order, saleDate, employeeId)) {
                break;
            }
            order.markCompleted();
            ++completed;
        }
        current = current->next;
    }
    return completed;
}
