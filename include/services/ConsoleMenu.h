/*
 * Phase: 8 - Reports, Testing, and Submission
 *
 * Console Menu Contract
 * Responsibilities:
 * - Display the main menu and navigation.
 * - Dispatch choices to managers/services.
 * - Validate numeric/text input.
 * - Display operation success or clear error messages.
 * - Keep menu code separate from entity and data-structure logic.
 */

#pragma once

#include <iostream>
#include <string>

#include "ConsoleInput.h"
#include "FileManager.h"
#include "ReportManager.h"

class ConsoleMenu {
private:
    System& system;
    ConsoleInput input;
    ReportManager reports;
    const FileManager* files;

    void saveChanges() const {
        if (files != nullptr && !files->saveAll(system)) {
            std::cerr << "Changes are still in memory. The program will try saving again.\n";
        }
    }

    void printResult(bool success, const char* successMessage, const char* errorMessage) {
        if (success) {
            std::cout << successMessage << '\n';
            saveChanges();
        } else {
            std::cout << errorMessage << '\n';
        }
    }

    template <typename Record>
    static void displayRecord(const Record* record, const char* missingMessage) {
        if (record == nullptr) {
            std::cout << missingMessage << '\n';
            return;
        }
        record->display();
    }

    bool readActive(bool updating) {
        return !updating || input.integer("Active (1 yes, 0 no)", 0, 1) == 1;
    }

    Book readBook(int id, bool updating) {
        const std::string title = input.text("Title");
        const std::string author = input.text("Author");
        const std::string category = input.text("Category");
        const double price = input.price("Price");
        const int stock = input.integer("Stock quantity", 0);
        const int supplierId = input.integer("Supplier ID");
        return Book(id, title, author, category, price, stock, supplierId, readActive(updating));
    }

    void manageBooks() {
        BookManager& books = system.books;
        while (true) {
            std::cout << "\nBooks\n1. Add\n2. Update\n3. Delete\n4. Search by ID\n"
                        "5. Search by title\n6. List all\n7. List by title\n8. List by price\n0. Back\n";
            switch (input.integer("Choice", 0, 8)) {
                case 0: return;
                case 1: {
                    const int id = input.integer("Book ID");
                    if (books.searchByID(id) != nullptr) {
                        std::cout << "A book with that ID already exists.\n";
                        break;
                    }
                    printResult(books.add(readBook(id, false)), "Book added.",
                                "Book could not be added. Check the supplier ID.");
                    break;
                }
                case 2: {
                    const int id = input.integer("Book ID");
                    if (books.searchByID(id) == nullptr) {
                        std::cout << "Book not found.\n";
                        break;
                    }
                    printResult(books.update(id, readBook(id, true)), "Book updated.",
                                "Book could not be updated. Check the supplier ID.");
                    break;
                }
                case 3: {
                    const int id = input.integer("Book ID");
                    if (books.searchByID(id) == nullptr) {
                        std::cout << "Book not found.\n";
                        break;
                    }
                    printResult(books.remove(id), "Book deleted.", "Cannot delete a book with pending orders.");
                    break;
                }
                case 4: displayRecord(books.searchByID(input.integer("Book ID")), "Book not found."); break;
                case 5: displayRecord(books.searchByTitle(input.text("Title")), "Book not found."); break;
                case 6: books.display(); break;
                case 7: books.displaySortedByTitle(); break;
                case 8: books.displaySortedByPrice(); break;
            }
        }
    }

    template <typename Contact>
    Contact readContact(int id, bool updating) {
        const std::string name = input.text("Name");
        const std::string phone = input.text("Phone");
        const std::string address = input.text("Address");
        return Contact(id, name, phone, address, readActive(updating));
    }

    Employee readEmployee(int id, bool updating) {
        const std::string name = input.text("Full name");
        const std::string role = input.text("Role");
        const std::string phone = input.text("Phone");
        return Employee(id, name, role, phone, readActive(updating));
    }

    int readPeopleChoice(const char* heading) {
        std::cout << '\n' << heading << "\n1. Add\n2. Update\n3. Deactivate\n"
                    "4. Search by ID\n5. List all\n6. List active\n0. Back\n";
        return input.integer("Choice", 0, 6);
    }

    static bool canEditPerson(bool updating, bool exists) {
        if (updating && !exists) {
            std::cout << "Record not found.\n";
            return false;
        }
        if (!updating && exists) {
            std::cout << "A record with that ID already exists.\n";
            return false;
        }
        return true;
    }

    void printEditResult(bool updating, bool success) {
        if (updating) {
            printResult(success, "Record updated.", "Record could not be updated. Check the entered fields.");
        } else {
            printResult(success, "Record added.", "Record could not be added. Check the entered fields.");
        }
    }

    template <typename Manager>
    static void displayPeople(const Manager& manager) {
        if (manager.getCount() == 0) {
            std::cout << "No records to display.\n";
        } else {
            manager.displayAll();
        }
    }

    void manageCustomers() {
        CustomerManager& customers = system.customers;
        while (true) {
            const int choice = readPeopleChoice("Customers");
            switch (choice) {
                case 0: return;
                case 1:
                case 2: {
                    const int id = input.integer("Customer ID");
                    const bool updating = choice == 2;
                    if (!canEditPerson(updating, customers.searchCustomer(id) != nullptr)) {
                        break;
                    }
                    const Customer customer = readContact<Customer>(id, updating);
                    const bool success = updating ? customers.updateCustomer(id, customer) : customers.addCustomer(customer);
                    printEditResult(updating, success);
                    break;
                }
                case 3:
                    printResult(customers.deleteCustomer(input.integer("Customer ID")), "Record deactivated.", "Record not found.");
                    break;
                case 4: displayRecord(customers.searchCustomer(input.integer("Customer ID")), "Record not found."); break;
                case 5: displayPeople(customers); break;
                case 6: customers.displayActiveOnly(); break;
            }
        }
    }

    void manageSuppliers() {
        SupplierManager& suppliers = system.suppliers;
        while (true) {
            const int choice = readPeopleChoice("Suppliers");
            switch (choice) {
                case 0: return;
                case 1:
                case 2: {
                    const int id = input.integer("Supplier ID");
                    const bool updating = choice == 2;
                    if (!canEditPerson(updating, suppliers.searchSupplier(id) != nullptr)) {
                        break;
                    }
                    const Supplier supplier = readContact<Supplier>(id, updating);
                    const bool success = updating ? suppliers.updateSupplier(id, supplier) : suppliers.addSupplier(supplier);
                    printEditResult(updating, success);
                    break;
                }
                case 3:
                    printResult(suppliers.deleteSupplier(input.integer("Supplier ID")), "Record deactivated.", "Record not found.");
                    break;
                case 4: displayRecord(suppliers.searchSupplier(input.integer("Supplier ID")), "Record not found."); break;
                case 5: displayPeople(suppliers); break;
                case 6: suppliers.displayActiveOnly(); break;
            }
        }
    }

    void manageEmployees() {
        EmployeeManager& employees = system.employees;
        while (true) {
            const int choice = readPeopleChoice("Employees");
            switch (choice) {
                case 0: return;
                case 1:
                case 2: {
                    const int id = input.integer("Employee ID");
                    const bool updating = choice == 2;
                    if (!canEditPerson(updating, employees.searchEmployee(id) != nullptr)) {
                        break;
                    }
                    const Employee employee = readEmployee(id, updating);
                    const bool success = updating ? employees.updateEmployee(id, employee) : employees.addEmployee(employee);
                    printEditResult(updating, success);
                    break;
                }
                case 3:
                    printResult(employees.deleteEmployee(input.integer("Employee ID")), "Record deactivated.", "Record not found.");
                    break;
                case 4: displayRecord(employees.searchEmployee(input.integer("Employee ID")), "Record not found."); break;
                case 5: displayPeople(employees); break;
                case 6: employees.displayActiveOnly(); break;
            }
        }
    }

    void enterOrder(bool updating) {
        OrderManager& orders = system.orders;
        const int id = input.integer("Order ID");
        const Order* existing = orders.searchOrder(id);
        int customerId;
        if (updating) {
            if (existing == nullptr || !existing->isPending()) {
                std::cout << "Enter the ID of an existing pending order to update it.\n";
                return;
            }
            customerId = existing->getCustomerId();
        } else {
            if (existing != nullptr) {
                std::cout << "An order with that ID already exists.\n";
                return;
            }
            customerId = input.integer("Customer ID");
            const Customer* customer = system.customers.searchCustomer(customerId);
            if (customer == nullptr || !customer->getActive()) {
                std::cout << "Choose an existing active customer.\n";
                return;
            }
        }
        const int bookId = input.integer("Book ID");
        const Book* book = system.books.searchByID(bookId);
        if (book == nullptr || !book->isActive()) {
            std::cout << "Choose an existing active book.\n";
            return;
        }
        const int quantity = input.integer("Quantity");
        const std::string date = input.date("Order date (YYYY-MM-DD)");
        const Order order(id, customerId, bookId, quantity, date, OrderStatus::Pending);
        if (updating) {
            printResult(orders.updateOrder(id, order), "Order updated.", "Order could not be updated.");
        } else {
            printResult(orders.createOrder(order), "Order queued.", "Order could not be created.");
        }
    }

    void processOrders() {
        OrderManager& orders = system.orders;
        if (orders.firstPendingOrder() == nullptr) {
            std::cout << "No pending orders.\n";
            return;
        }
        const std::string date = input.date("Sale date (YYYY-MM-DD)");
        const int employeeId = input.integer("Employee ID (0 if none)", 0);
        const Employee* employee = system.employees.searchEmployee(employeeId);
        if (employeeId != 0 && (employee == nullptr || !employee->isActive())) {
            std::cout << "Choose an active employee or enter 0.\n";
            return;
        }

        const int completed = orders.processPendingOrders(system.transactions, date, employeeId);
        std::cout << "Orders completed: " << completed << '\n';
        if (completed > 0) {
            saveChanges();
        }
        const Order* waiting = orders.firstPendingOrder();
        if (waiting != nullptr) {
            std::cout << "Order " << waiting->getOrderId() << " could not be fulfilled. Later orders are still waiting.\n";
        }
    }

    void manageOrders() {
        OrderManager& orders = system.orders;
        while (true) {
            std::cout << "\nOrders\n1. Create\n2. Update pending order\n3. Cancel pending order\n"
                        "4. Search by ID\n5. List all\n6. Process pending orders\n0. Back\n";
            switch (input.integer("Choice", 0, 6)) {
                case 0: return;
                case 1: enterOrder(false); break;
                case 2: enterOrder(true); break;
                case 3:
                    printResult(orders.cancelOrder(input.integer("Order ID")), "Order cancelled.",
                                "Only an existing pending order can be cancelled.");
                    break;
                case 4: displayRecord(orders.searchOrder(input.integer("Order ID")), "Order not found."); break;
                case 5: orders.displayAll(); break;
                case 6: processOrders(); break;
            }
        }
    }

    void recordTransaction(bool restock) {
        const int bookId = input.integer("Book ID");
        const Book* book = system.books.searchByID(bookId);
        if (book == nullptr || !book->isActive()) {
            std::cout << "Choose an existing active book.\n";
            return;
        }
        const int partyId = input.integer(restock ? "Supplier ID" : "Customer ID");
        const int quantity = input.integer("Quantity");
        if (!restock && !book->hasStock(quantity)) {
            std::cout << "Insufficient stock. Available: " << book->getStockQuantity() << '\n';
            return;
        }
        const std::string date = input.date("Transaction date (YYYY-MM-DD)");
        const int employeeId = input.integer("Employee ID (0 if none)", 0);

        if (restock) {
            const double cost = input.price("Unit cost");
            printResult(system.transactions.recordRestock(date, bookId, partyId, employeeId, quantity, cost),
                        "Restock recorded.", "Restock rejected. Check the supplier, employee, and stock quantity.");
        } else {
            printResult(system.transactions.recordSale(date, bookId, partyId, employeeId, quantity),
                        "Sale recorded.", "Sale rejected. Check the customer and employee status.");
        }
    }

    void manageTransactions() {
        TransactionManager& transactions = system.transactions;
        while (true) {
            std::cout << "\nTransactions\n1. Record sale\n2. Record restock\n3. List history\n"
                         "4. Search by ID\n5. Search by date\n0. Back\n";
            switch (input.integer("Choice", 0, 5)) {
                case 0: return;
                case 1: recordTransaction(false); break;
                case 2: recordTransaction(true); break;
                case 3: transactions.displayHistory(); break;
                case 4:
                    displayRecord(transactions.searchTransaction(input.integer("Transaction ID")), "Transaction not found.");
                    break;
                case 5:
                    TransactionManager::displayTransactionsByDate(transactions, input.date("Date (YYYY-MM-DD)"));
                    break;
            }
        }
    }

    void showReports() {
        while (true) {
            std::cout << "\nReports\n1. System summary\n2. Low stock\n3. Pending orders\n"
                        "4. Transaction history\n0. Back\n";
            switch (input.integer("Choice", 0, 4)) {
                case 0: return;
                case 1: reports.displaySummary(); break;
                case 2: reports.displayLowStock(input.integer("Maximum stock to include", 0)); break;
                case 3: reports.displayPendingOrders(); break;
                case 4: system.transactions.displayHistory(); break;
            }
        }
    }

public:
    explicit ConsoleMenu(System& system, std::istream& source = std::cin, const FileManager* files = nullptr)
        : system(system), input(source), reports(system), files(files) {}

    void run() {
        try {
            while (true) {
                std::cout << "\nBook Shop Management\n1. Books\n2. Customers\n3. Suppliers\n"
                            "4. Employees\n5. Orders\n6. Transactions\n7. Reports\n0. Exit\n";
                switch (input.integer("Choice", 0, 7)) {
                    case 0: return;
                    case 1: manageBooks(); break;
                    case 2: manageCustomers(); break;
                    case 3: manageSuppliers(); break;
                    case 4: manageEmployees(); break;
                    case 5: manageOrders(); break;
                    case 6: manageTransactions(); break;
                    case 7: showReports(); break;
                }
            }
        } catch (const ConsoleInput::EndOfInput&) {
            std::cout << '\n';
        }
    }
};
