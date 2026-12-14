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
#include <climits>
#include <cmath>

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

    bool canAddToHistory(const Transaction& transaction) const {
        return transaction.isValid() && searchTransaction(transaction.getTransactionId()) == nullptr;
    }

    void addToHistory(const Transaction& transaction) {
        history.push(transaction);
        if (transaction.getTransactionId() > highestTransactionId) {
            highestTransactionId = transaction.getTransactionId();
        }
    }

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
            if (supplier == nullptr || !supplier->isActive() || quantity > INT_MAX - currentStock) {
                return false;
            }
            newStock = currentStock + quantity;
        }

        addToHistory(transaction);
        book->setStockQuantity(newStock);
        return true;
    }

    bool recordNextTransaction(const char* type, const std::string& date, int bookId, int customerId,
                               int supplierId, int employeeId, int quantity, double unitPrice, int orderId) {
        if (highestTransactionId == INT_MAX) {
            return false;
        }

        const double total = std::round(quantity * unitPrice * 100) / 100;
        if (!std::isfinite(total)) {
            return false;
        }

        return recordTransaction(Transaction(highestTransactionId + 1, type, date, bookId, customerId,
                                             supplierId, employeeId, quantity, unitPrice, total, orderId));
    }

public:
    TransactionManager(BookManager& books, CustomerManager& customers,
        SupplierManager& suppliers, EmployeeManager& employees)
        : books(books), customers(customers), suppliers(suppliers), employees(employees) {}

    TransactionManager(const TransactionManager&) = delete;
    TransactionManager& operator=(const TransactionManager&) = delete;

    bool recordTransaction(const Transaction& transaction) {
        return canAddToHistory(transaction) && applyTransaction(transaction);
    }

    bool restoreTransaction(const Transaction& transaction) {
        if (!canAddToHistory(transaction)) {
            return false;
        }
        // books.csv already contains the stock after this transaction.
        addToHistory(transaction);
        return true;
    }

    bool recordOrderSale(const Order& order, const std::string& saleDate, int employeeId = 0) {
        const Book* book = books.searchByID(order.getBookId());
        if (book == nullptr || !order.canBeFulfilled(book->getStockQuantity())) {
            return false;
        }

        return recordNextTransaction("Sale", saleDate, order.getBookId(), order.getCustomerId(), 0, employeeId, order.getQuantity(), book->getPrice(), order.getOrderId());
    }

    bool recordSale(const std::string& date, int bookId, int customerId, int employeeId, int quantity) {
        const Book* book = books.searchByID(bookId);
        const Customer* customer = customers.searchCustomer(customerId);
        if (book == nullptr || customer == nullptr || !customer->getActive()) {
            return false;
        }

        return recordNextTransaction("Sale", date, bookId, customerId, 0, employeeId, quantity, book->getPrice(), 0);
    }

    bool recordRestock(const std::string& date, int bookId, int supplierId, int employeeId, int quantity, double unitCost) {
        return recordNextTransaction("Restock", date, bookId, 0, supplierId, employeeId, quantity, unitCost, 0);
    }

    int getCount() const {
        return history.size;
    }

    const Transaction* searchTransaction(int transactionId) const {
        return history.findIf([transactionId](const Transaction& transaction) {
            return transaction.getTransactionId() == transactionId;
        });
    }

    template <typename Visitor>
    void forEachTransaction(Visitor visit) const {
        for (const StackNode<Transaction>* current = history.top; current != nullptr; current = current->next) {
            visit(current->data);
        }
    }

    static void displayTransactionsByDate(const TransactionManager& manager, const std::string& date) {
        bool found = false;
        for (const StackNode<Transaction>* current = manager.history.top;
            current != nullptr; current = current->next) {
            if (current->data.getDate() == date) {
                current->data.display();
                std::cout << '\n';
                found = true;
            }
        }
        if (!found) {
            std::cout << "No transactions on " << date << ".\n";
        }
    }

    void displayHistory() const {
        if (history.top == nullptr) {
            std::cout << "No transactions to display.\n";
            return;
        }
        for (const StackNode<Transaction>* current = history.top; current != nullptr; current = current->next) {
            current->data.display();
            std::cout << '\n';
        }
    }
};

inline int OrderManager::processPendingOrders(TransactionManager& transactions, const std::string& saleDate, int employeeId) {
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
