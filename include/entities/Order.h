/*
 * Phase: 3 - Entity Classes
 *
 * Order Entity Contract
 * =====================
 *
 * Purpose:
 * - Represent one customer order.
 *
 * Private data:
 * - int orderId
 * - int customerId
 * - int bookId
 * - int quantity
 * - std::string date
 * - OrderStatus status
 *
 * Suggested public ADT:
 * - Order()
 * - Order(int orderId, int customerId, int bookId, int quantity,
 *         std::string date, OrderStatus status)
 * - getOrderId(), getCustomerId(), getBookId(), getQuantity(),
 *   getDate(), getStatus()
 * - setOrderId(int), setCustomerId(int), setBookId(int), setQuantity(int),
 *   setDate(...), setStatus(OrderStatus)
 * - bool isValid() const
 * - bool canBeFulfilled(int availableStock) const
 * - bool markPending(), markCompleted(), markCancelled()
 * - bool isPending() const
 * - void display() const
 * - std::string toCsvRow() const
 * - bool fromCsvRow(const std::string& row)
 *
 * Required behaviour:
 * - Order ID, customer ID, and book ID must be positive.
 * - Quantity must be positive.
 * - Dates must match the YYYY-MM-DD format.
 * - OrderStatus values are Pending (0), Completed (1), and Cancelled (2).
 * - Valid status transitions must be explicit:
 *   Pending -> Completed or Cancelled; Completed/Cancelled -> no normal change.
 * - A valid pending order can be fulfilled when current stock covers its quantity.
 * - The Order class must not modify stock or the pending Queue directly.
 */
#pragma once
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../validation/Date.h"

enum class OrderStatus {
    Pending = 0,
    Completed = 1,
    Cancelled = 2
};

class Order {
private:
    int orderId;
    int customerId;
    int bookId;
    int quantity;
    std::string date;
    OrderStatus status;
public:
    Order() : Order(0, 0, 0, 0, "", OrderStatus::Pending) {}

    Order(int orderId, int customerId, int bookId, int quantity, std::string date, OrderStatus status)
        : orderId(orderId), customerId(customerId), bookId(bookId), quantity(quantity),
        date(date), status(status) {}
    int getOrderId() const { return orderId; }
    int getCustomerId() const { return customerId; }
    int getBookId() const { return bookId; }
    int getQuantity() const { return quantity; }
    const std::string& getDate() const { return date; }
    OrderStatus getStatus() const { return status; }

    bool setOrderId(int &id) {
        if (id <= 0) return false;
        orderId = id;
        return true;
    }
    bool setCustomerId(int &id) {
        if (id <= 0) return false;
        customerId = id;
        return true;
    }
    bool setBookId(int &id) {
        if (id <= 0) return false;
        bookId = id;
        return true;
    }
    bool setQuantity(int &value) {
        if (value <= 0) return false;
        quantity = value;
        return true;
    }
    bool setDate(std::string &date) {
        if (!hasDateFormat(date)) return false;
        this->date = date;
        return true;
    }
    bool setStatus(OrderStatus status) {
        if (!isPending() || (status != OrderStatus::Completed && status != OrderStatus::Cancelled)) {
            return false;
        }
        this->status = status;
        return true;
    }

    bool isValid() const {
        return orderId > 0 && customerId > 0 && bookId > 0 && quantity > 0 &&
            hasDateFormat(date) && status >= OrderStatus::Pending && status <= OrderStatus::Cancelled;
    }

    bool canBeFulfilled(int availableStock) const {
        return isPending() && isValid() && availableStock >= quantity;
    }

    bool isPending() const {
        return status == OrderStatus::Pending;
    }

    bool markPending() {
        return setStatus(OrderStatus::Pending);
    }

    bool markCompleted() {
        return setStatus(OrderStatus::Completed);
    }

    bool markCancelled() {
        return setStatus(OrderStatus::Cancelled);
    }

    void display() const {
        std::string statusName = "Unknown";
        switch (status) {
            case OrderStatus::Pending: statusName = "Pending"; break;
            case OrderStatus::Completed: statusName = "Completed"; break;
            case OrderStatus::Cancelled: statusName = "Cancelled"; break;
        }
        std::cout << "Order ID: " << orderId << '\n'
                    << "Customer ID: " << customerId << '\n'
                    << "Book ID: " << bookId << '\n'
                    << "Quantity: " << quantity << '\n'
                    << "Date: " << date << '\n'
                    << "Status: " << statusName << '\n';
    }

    std::string toCsvRow() const {
        return std::to_string(orderId) + "," + std::to_string(customerId) + "," +
            std::to_string(bookId) + "," + std::to_string(quantity) + "," + date + "," +
            std::to_string(static_cast<int>(status));
    }

    bool fromCsvRow(const std::string& row) {
        if (row.empty() || row.back() == ',') {
            return false;
        }

        std::stringstream ss(row);
        std::string field;
        std::string parsedDate;
        int parsedStatus = 0;
        int parsedNumbers[4] = {};
        int fieldIndex = 0;
        while (std::getline(ss, field, ',')) {
            if (fieldIndex == 4) {
                parsedDate = field;
            } else if (fieldIndex < 6) {
                std::size_t length;
                int value;
                try {
                    value = std::stoi(field, &length);
                } catch (const std::logic_error&) {
                    return false;
                }
                if (length != field.size()) {
                    return false;
                }
                if (fieldIndex == 5) {
                    parsedStatus = value;
                } else {
                    if (value <= 0) {
                        return false;
                    }
                    parsedNumbers[fieldIndex] = value;
                }
            } else {
                return false;
            }
            ++fieldIndex;
        }

        if (fieldIndex != 6 || parsedStatus < static_cast<int>(OrderStatus::Pending) ||
            parsedStatus > static_cast<int>(OrderStatus::Cancelled)) {
            return false;
        }

        Order parsedOrder(parsedNumbers[0], parsedNumbers[1], parsedNumbers[2], parsedNumbers[3],
                        parsedDate, static_cast<OrderStatus>(parsedStatus));
        if (!parsedOrder.isValid()) {
            return false;
        }

        *this = parsedOrder;
        return true;
    }
};
