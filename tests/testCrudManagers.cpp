/*
 * Phase: 5 - Other CRUD Managers
 *
 * BookManager smoke test.
 * Customer, Supplier, and Employee manager tests can be added when those
 * managers are implemented.
 */

#include <iostream>
#include "managers/BookManager.h"

using namespace std;

int main() {
    CustomerManager customers;
    SupplierManager suppliers;
    OrderManager orders(customers);
    BookManager manager(suppliers, orders);
    suppliers.addSupplier(Supplier(1, "Supplier", "5550200", "Address", true));
    customers.addCustomer(Customer(1, "Customer", "5550100", "Address", true));

    Book firstBook(10, "First Book", "Author One", "Fiction", 12.50, 5, 1, true);
    manager.add(firstBook);

    Book* found = manager.searchByID(10);
    if (found == nullptr || found->getTitle() != "First Book") {
        cerr << "FAIL: adding or searching for a book" << endl;
        return 1;
    }

    manager.add(Book(10, "Duplicate", "Author Two", "Fiction", 15.00, 3, 1, true));
    if (manager.searchByID(10) != found || found->getTitle() != "First Book") {
        cerr << "FAIL: duplicate book ID was added" << endl;
        return 1;
    }

    Book updatedBook(10, "Updated Book", "Author One", "Fiction", 14.00, 7, 1, true);
    if (!manager.update(10, updatedBook) ||
        manager.searchByID(10) != found ||
        found->getTitle() != "Updated Book") {
        cerr << "FAIL: updating a book" << endl;
        return 1;
    }

    Book wrongId(11, "Wrong ID", "Author One", "Fiction", 14.00, 7, 1, true);
    if (manager.update(10, wrongId) || found->getTitle() != "Updated Book") {
        cerr << "FAIL: update accepted a different book ID" << endl;
        return 1;
    }

    Book unknownSupplier(10, "Unknown Supplier", "Author One", "Fiction", 14.00, 7, 99, true);
    if (manager.update(10, unknownSupplier) || found->getSupplierId() != 1) {
        cerr << "FAIL: update accepted an unknown supplier" << endl;
        return 1;
    }
    unknownSupplier.setBookId(30);
    manager.add(unknownSupplier);
    if (manager.searchByID(30) != nullptr || manager.getBooks().getSize() != 1) {
        cerr << "FAIL: add accepted an unknown supplier" << endl;
        return 1;
    }

    Book secondBook(20, "Second Book", "Author Two", "History", 20.00, 2, 1, true);
    manager.add(secondBook);

    orders.createOrder(Order(1, 1, 10, 1, "2026-12-09", OrderStatus::Pending));
    manager.remove(10);
    if (manager.searchByID(10) == nullptr) {
        cerr << "FAIL: deleted a book with a pending order" << endl;
        return 1;
    }
    orders.cancelOrder(1);
    manager.remove(10);
    if (manager.searchByID(10) != nullptr || manager.searchByID(20) == nullptr) {
        cerr << "FAIL: deleting a book or preserving another book" << endl;
        return 1;
    }

    if (manager.searchByID(999) != nullptr) {
        cerr << "FAIL: missing ID search should return nullptr" << endl;
        return 1;
    }

    cout << "BookManager smoke test passed." << endl;
    return 0;
}
