/*
 * Phase: 7 - Persistence and Integration
 *
 * File Manager Contract
 * =====================
 * Responsibilities:
 * - Load and save entities and pending order IDs using approved text/CSV format.
 * - Rebuild BST and Hash Table indexes after books are loaded.
 * - Restore Queue order consistently (oldest order enqueued first).
 * - Handle missing, unreadable, or malformed files without silent failure.
 * - Report whether each load/save operation succeeded.
 *
 * Confirmed File & Data Format Decisions:
 * - Delimiter: Standard comma (','). Text inputs must disallow or sanitize literal commas.
 * - Order and transaction dates use YYYY-MM-DD (e.g. 2026-01-05).
 * - The active column uses 0 for Inactive and 1 for Active.
 * - Optional IDs: 0 denotes not applicable (e.g. customerId = 0 in restock transaction).
 * - Save timing: Save on every state-mutating operation (CRUD, sale, restock) and upon clean exit.
 *
 * Exact CSV Column Schemas:
 * - data/books.csv:
 *   bookId,title,author,category,price,stockQuantity,supplierId,active
 * - data/customers.csv:
 *   customerId,fullName,phone,address,active
 * - data/suppliers.csv:
 *   supplierId,name,phone,address,active
 * - data/employees.csv:
 *   employeeId,fullName,role,phone,active
 * - data/orders.csv:
 *   orderId,customerId,bookId,quantity,date,status
 * - data/transactions.csv:
 *   transactionId,transactionType,date,bookId,customerId,supplierId,employeeId,quantity,unitPrice,totalAmount,orderId
 * - data/pending_queue.csv:
 *   orderId (one per row, preserving FIFO enqueue order)
 *
 * Startup Rebuild Sequence:
 * 1. Load customers, suppliers, and employees before loading records that use them.
 * 2. Add books through BookManager to rebuild the Linked List, BST, and Hash Table.
 * 3. Read orders and restore their pending order using pending_queue.csv.
 * 4. Push transactions oldest to newest so the latest transaction is on top.
 */

#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "System.h"

using namespace std;

class FileManager {
private:
    enum DataFile { Suppliers, Customers, Employees, Books, Orders, Transactions, PendingQueue, FileCount };

    string directory;

    string path(int file) const {
        const char* names[] = {"suppliers.csv", "customers.csv", "employees.csv", "books.csv", "orders.csv", "transactions.csv", "pending_queue.csv"};
        return directory + '/' + names[file];
    }

    template <typename ReadRow>
    bool readRows(DataFile file, ReadRow readRow) const {
        const string filename = path(file);
        ifstream input(filename);
        if (!input.is_open()) {
            bool exists;
            if (!checkFile(filename, exists)) {
                return false;
            }
            if (!exists) {
                return true; // There are no saved rows for this file yet.
            }
            cerr << "Could not open " << filename << " for reading.\n";
            return false;
        }

        string row;
        int line = 0;
        while (getline(input, row)) {
            ++line;
            if (!row.empty() && row.back() == '\r') {
                row.pop_back();
            }

            bool valid = false;
            try {
                valid = !row.empty() && row.back() != ',' && readRow(row);
            } catch (const logic_error&) {
                // Some entity parsers throw when a field cannot be converted to a number.
            }
            if (!valid) {
                cerr << "Invalid record in " << filename << " on line " << line << ".\n";
                return false;
            }
        }
        if (input.bad() || !input.eof()) {
            cerr << "Could not finish reading " << filename << ".\n";
            return false;
        }
        return true;
    }

    template <typename Record, typename Store>
    bool loadRecords(DataFile file, Store store) const {
        return readRows(file, [&](const string& row) {
            Record record;
            return record.fromCsvRow(row) && store(record);
        });
    }

    bool loadOrders(System& system) const {
        LinkedList<Order> savedOrders;
        int pendingCount = 0;
        if (!loadRecords<Order>(Orders, [&](const Order& order) {
            if (order.isPending()) {
                if (system.books.searchByID(order.getBookId()) == nullptr) {
                    return false;
                }
                ++pendingCount;
            }
            savedOrders.insertAtEnd(order);
            return true;
        })) {
            return false;
        }

        Queue<Order> pending;
        if (!readRows(PendingQueue, [&](const string& row) {
            string::size_type length;
            const int id = stoi(row, &length);
            const auto matchesId = [id](const Order& order) { return order.getOrderId() == id; };
            const Order* order = savedOrders.findIf(matchesId);
            if (length != row.size() || order == nullptr || !order->isPending() || pending.findIf(matchesId)) {
                return false;
            }
            pending.enqueue(*order);
            return true;
        })) {
            return false;
        }
        if (pending.getSize() != pendingCount) {
            cerr << path(PendingQueue) << " must list every pending order once.\n";
            return false;
        }

        // The manager uses one queue for all statuses. Fill its pending positions in FIFO order.
        bool restored = true;
        savedOrders.forEach([&](const Order& order) {
            if (restored) {
                restored = system.orders.restoreOrder(order.isPending() ? pending.dequeue() : order);
            }
        });
        if (!restored) {
            cerr << "Could not restore " << path(Orders) << ". Check order IDs and customer IDs.\n";
        }
        return restored;
    }

    template <typename Record>
    static void writeList(ostream& output, const LinkedList<Record>& records) {
        records.forEach([&output](const Record& record) { output << record.toCsvRow() << '\n'; });
    }

    template <typename Record>
    static void writeReversed(ostream& output, Stack<const Record*>& records) {
        while (!records.isEmpty()) {
            output << records.pop()->toCsvRow() << '\n';
        }
    }

    bool writeTemporaryFiles(const System& system, int& opened) const {
        // Finish writing all seven files before replacing any of the saved data.
        ofstream files[FileCount];
        for (; opened < FileCount; ++opened) {
            const string temporary = path(opened) + ".tmp";
            files[opened].open(temporary);
            if (!files[opened]) {
                cerr << "Could not open " << temporary << " for writing.\n";
                return false;
            }
        }

        // Suppliers are inserted at the front when loaded, so save the oldest first.
        Stack<const Supplier*> suppliers;
        system.suppliers.getSuppliers().forEach([&suppliers](const Supplier& supplier) { suppliers.push(&supplier); });
        writeReversed(files[Suppliers], suppliers);
        writeList(files[Customers], system.customers.getCustomers());
        writeList(files[Employees], system.employees.getEmployees());
        writeList(files[Books], system.books.getBooks());

        system.orders.forEachOrder([&files](const Order& order) {
            files[Orders] << order.toCsvRow() << '\n';
            if (order.isPending()) {
                files[PendingQueue] << order.getOrderId() << '\n';
            }
        });

        Stack<const Transaction*> transactions;
        system.transactions.forEachTransaction([&transactions](const Transaction& transaction) {
            transactions.push(&transaction);
        });
        writeReversed(files[Transactions], transactions);

        for (int i = 0; i < FileCount; ++i) {
            files[i].close();
            if (!files[i]) {
                cerr << "Could not finish writing " << path(i) << ".tmp.\n";
                return false;
            }
        }
        return true;
    }

    static bool checkFile(const string& filename, bool& exists) {
        try {
            const auto status = filesystem::status(filename);
            exists = filesystem::exists(status);
            if (!exists) {
                return true;
            }
            if (filesystem::is_regular_file(status) && ifstream(filename)) {
                return true;
            }
        } catch (const filesystem::filesystem_error& error) {
            cerr << error.what() << '\n';
            return false;
        }
        cerr << "Could not read " << filename << ".\n";
        return false;
    }

    bool checkPreviousSave() const {
        const char* extensions[] = {".bak", ".tmp"};
        for (int i = 0; i < FileCount; ++i) {
            for (const char* extension : extensions) {
                const string filename = path(i) + extension;
                bool exists;
                if (!checkFile(filename, exists)) {
                    return false;
                }
                if (exists) {
                    cerr << "Found " << filename << " from an unfinished save. Check the data files before continuing.\n";
                    return false;
                }
            }
        }
        return true;
    }

    static bool moveFile(const string& from, const string& to) {
        try {
            filesystem::rename(from, to);
            return true;
        } catch (const filesystem::filesystem_error& error) {
            cerr << "Could not move " << from << " to " << to << ". " << error.code().message() << '\n';
            return false;
        }
    }

    static bool removeFile(const string& filename) {
        try {
            filesystem::remove(filename);
            return true;
        } catch (const filesystem::filesystem_error& error) {
            cerr << "Could not remove " << filename << ". " << error.code().message() << '\n';
            return false;
        }
    }

    bool replaceFiles(const bool existing[]) const {
        // Keep the old files until every replacement succeeds.
        int replaced = 0;
        for (; replaced < FileCount; ++replaced) {
            const string filename = path(replaced);
            if (existing[replaced] && !moveFile(filename, filename + ".bak")) {
                break;
            }
            if (!moveFile(filename + ".tmp", filename)) {
                if (existing[replaced]) {
                    moveFile(filename + ".bak", filename);
                }
                break;
            }
        }

        if (replaced != FileCount) {
            // Keep the previous snapshot if replacing any file failed.
            for (int i = 0; i < replaced; ++i) {
                const string filename = path(i);
                removeFile(filename);
                if (existing[i]) {
                    moveFile(filename + ".bak", filename);
                }
            }
            return false;
        }

        bool cleanedUp = true;
        for (int i = 0; i < FileCount; ++i) {
            if (existing[i] && !removeFile(path(i) + ".bak")) {
                cleanedUp = false;
            }
        }
        return cleanedUp;
    }

public:
    explicit FileManager(string directory = "data") : directory(directory) {}

    // Load into a new System. The caller should use it only if this returns true.
    bool loadAll(System& system) const {
        return checkPreviousSave() &&
            loadRecords<Supplier>(Suppliers, [&](const Supplier& supplier) { return system.suppliers.addSupplier(supplier); }) &&
            loadRecords<Customer>(Customers, [&](const Customer& customer) { return system.customers.addCustomer(customer); }) &&
            loadRecords<Employee>(Employees, [&](const Employee& employee) { return system.employees.addEmployee(employee); }) &&
            loadRecords<Book>(Books, [&](const Book& book) { return system.books.add(book); }) &&
            loadOrders(system) &&
            loadRecords<Transaction>(Transactions, [&](const Transaction& transaction) {
                return system.transactions.restoreTransaction(transaction);
            });
    }

    bool saveAll(const System& system) const {
        if (!checkPreviousSave()) {
            return false;
        }

        bool existing[FileCount];
        for (int i = 0; i < FileCount; ++i) {
            if (!checkFile(path(i), existing[i])) {
                return false;
            }
        }

        int opened = 0;
        if (writeTemporaryFiles(system, opened) && replaceFiles(existing)) {
            return true;
        }
        for (int i = 0; i < opened; ++i) {
            removeFile(path(i) + ".tmp");
        }
        return false;
    }
};
