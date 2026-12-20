/*
 * Phase: 3 - Entity Classes
 *
 * Transaction Entity Contract
 * ===========================
 *
 * Purpose:
 * - Represent an immutable-style history record in the Transaction Stack.
 *
 * Private data:
 * - int transactionId
 * - std::string transactionType
 * - std::string date
 * - int bookId
 * - int customerId (0 means not applicable)
 * - int supplierId (0 means not applicable)
 * - int employeeId (0 means not applicable)
 * - int quantity
 * - double unitPrice
 * - double totalAmount
 * - int orderId (0 means not applicable)
 *
 * Suggested public ADT:
 * - Transaction()
 * - Transaction(int transactionId, const std::string& transactionType,
 *               const std::string& date, int bookId, int customerId,
 *               int supplierId, int employeeId, int quantity,
 *               double unitPrice, double totalAmount, int orderId)
 * - getTransactionId(), getTransactionType(), getDate(), getBookId(),
 *   getCustomerId(), getSupplierId(), getEmployeeId(), getQuantity(),
 *   getUnitPrice(), getTotalAmount(), getOrderId()
 * - set input methods may exist only if the project allows editing; history
 *   records should otherwise be created with a constructor and read through getters.
 * - bool isValid() const
 * - bool calculateAndVerifyTotal() const
 * - void display() const
 * - std::string toCsvRow() const
 * - bool fromCsvRow(const std::string& row)
 *
 * Required behaviour:
 * - Transaction ID and book ID must be positive.
 * - Type must be one of the approved values, such as Sale or Restock.
 * - Callers supply dates in YYYY-MM-DD format (e.g. 2026-01-05).
 * - Quantity must be positive.
 * - Unit price must be greater than or equal to zero.
 * - Totals are rounded to two decimal places after multiplication using std::round.
 * - Sale records should identify a customer and may identify an employee/order.
 * - Restock records should identify a supplier and must not require a customer.
 * - Optional IDs use 0 to mean not applicable.
 *
 * Ownership and history:
 * - The Stack owns Transaction nodes; records may be objects or pointers.
 * - Transaction objects do not modify books, stock, orders, or persistence files.
 */

#pragma once
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../validation/Date.h"

class Transaction {
private:
    int transactionId;
    std::string transactionType;
    std::string date;
    int bookId;
    int customerId;
    int supplierId;
    int employeeId;
    int quantity;
    double unitPrice;
    double totalAmount;
    int orderId;

    double roundedCents(double amount) const {
        return std::round(amount * 100);
    }

    std::string formattedTotal() const {
        std::ostringstream output;
        output << std::fixed << std::setprecision(2) << roundedCents(totalAmount) / 100;
        return output.str();
    }

    static bool readAmount(const std::string& field, double& amount) {
        std::istringstream input(field);
        return (input >> amount) && input.eof() && std::isfinite(amount);
    }

public:
    Transaction() : Transaction(0, "", "", 0, 0, 0, 0, 0, 0, 0, 0) {}

    Transaction(int transactionId, const std::string& transactionType,
                const std::string& date, int bookId, int customerId,
                int supplierId, int employeeId, int quantity,
                double unitPrice, double totalAmount, int orderId)
            : transactionId(transactionId), transactionType(transactionType), date(date),
            bookId(bookId), customerId(customerId), supplierId(supplierId),
            employeeId(employeeId), quantity(quantity), unitPrice(unitPrice),
            totalAmount(totalAmount), orderId(orderId) {}

    int getTransactionId() const { return transactionId; }
    const std::string& getTransactionType() const { return transactionType; }
    const std::string& getDate() const { return date; }
    int getBookId() const { return bookId; }
    int getCustomerId() const { return customerId; }
    int getSupplierId() const { return supplierId; }
    int getEmployeeId() const { return employeeId; }
    int getQuantity() const { return quantity; }
    double getUnitPrice() const { return unitPrice; }
    double getTotalAmount() const { return totalAmount; }
    int getOrderId() const { return orderId; }

    bool calculateAndVerifyTotal() const {
        if (quantity <= 0 || unitPrice < 0 || totalAmount < 0) {
            return false;
        }
        const double expectedCents = roundedCents(quantity * unitPrice);
        return expectedCents == roundedCents(totalAmount);
    }

    bool isValid() const {
        return transactionId > 0 && bookId > 0 && quantity > 0 && hasDateFormat(date) &&
            customerId >= 0 && supplierId >= 0 && employeeId >= 0 && orderId >= 0 &&
            calculateAndVerifyTotal() &&
            ((transactionType == "Sale" && customerId > 0) ||
            (transactionType == "Restock" && supplierId > 0));
    }

    void display() const {
        std::cout   << "Transaction ID: " << transactionId << '\n'
                    << "Type: " << transactionType << '\n'
                    << "Date: " << date << '\n'
                    << "Book ID: " << bookId << '\n'
                    << "Customer ID: " << customerId << '\n'
                    << "Supplier ID: " << supplierId << '\n'
                    << "Employee ID: " << employeeId << '\n'
                    << "Quantity: " << quantity << '\n'
                    << "Unit Price: " << unitPrice << '\n'
                    << "Total Amount: " << formattedTotal() << '\n'
                    << "Order ID: " << orderId << '\n';
    }

    std::string toCsvRow() const {
        std::ostringstream priceText;
        priceText.precision(std::numeric_limits<double>::max_digits10);
        priceText << unitPrice;
        return std::to_string(transactionId) + "," + transactionType + "," + date + "," +
            std::to_string(bookId) + "," + std::to_string(customerId) + "," +
            std::to_string(supplierId) + "," + std::to_string(employeeId) + "," +
            std::to_string(quantity) + "," + priceText.str() + "," +
            formattedTotal() + "," + std::to_string(orderId);
    }

    bool fromCsvRow(const std::string& row) {
        if (row.empty() || row.back() == ',') {
            return false;
        }

        std::stringstream ss(row);
        Transaction parsedTransaction;
        std::string field;
        int fieldIndex = 0;
        try {
            while (std::getline(ss, field, ',')) {
                std::size_t length = field.size();
                switch (fieldIndex) {
                    case 0:
                        parsedTransaction.transactionId = std::stoi(field, &length);
                        break;
                    case 1:
                        parsedTransaction.transactionType = field;
                        break;
                    case 2:
                        parsedTransaction.date = field;
                        break;
                    case 3:
                        parsedTransaction.bookId = std::stoi(field, &length);
                        break;
                    case 4:
                        parsedTransaction.customerId = std::stoi(field, &length);
                        break;
                    case 5:
                        parsedTransaction.supplierId = std::stoi(field, &length);
                        break;
                    case 6:
                        parsedTransaction.employeeId = std::stoi(field, &length);
                        break;
                    case 7:
                        parsedTransaction.quantity = std::stoi(field, &length);
                        break;
                    case 8:
                        if (!readAmount(field, parsedTransaction.unitPrice)) return false;
                        break;
                    case 9:
                        if (!readAmount(field, parsedTransaction.totalAmount)) return false;
                        break;
                    case 10:
                        parsedTransaction.orderId = std::stoi(field, &length);
                        break;
                    default:
                        return false;
                }
                if (length != field.size()) {
                    return false;
                }
                ++fieldIndex;
            }
        } catch (const std::invalid_argument&) {
            return false;
        } catch (const std::out_of_range&) {
            return false;
        }

        if (fieldIndex != 11 || !parsedTransaction.isValid()) {
            return false;
        }

        *this = parsedTransaction;
        return true;
    }
};
