/*
 * Phase: 7 - Persistence and Integration
 *
 * System Service Contract
 * Responsibilities:
 * - Coordinate managers and the File Manager.
 * - Load data at startup and save at agreed lifecycle points.
 * - Dispatch high-level workflows.
 * - Keep the menu and CRUD modules outside core coordination logic.
 */

#pragma once

#include "../managers/TransactionManager.h"

struct System {
    CustomerManager customers;
    SupplierManager suppliers;
    EmployeeManager employees;
    OrderManager orders;
    BookManager books;
    TransactionManager transactions;

    System()
        : orders(customers), books(suppliers, orders),
        transactions(books, customers, suppliers, employees) {}
};
