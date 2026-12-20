/*
 * Phase: 8 - Reports, Testing, and Submission
 *
 * Test menu input, system summary, low-stock report,
 * history report, pending-order report, and invalid input handling.
 */

#include <cassert>
#include <sstream>
#include <string>

#include "services/ConsoleMenu.h"

static std::string runMenu(System& system, const char* choices) {
    std::istringstream input(choices);
    std::ostringstream output;
    auto* previousOutput = std::cout.rdbuf(output.rdbuf());
    ConsoleMenu(system, input).run();
    std::cout.rdbuf(previousOutput);
    return output.str();
}

static void expect(const std::string& output, const char* message) {
    assert(output.find(message) != std::string::npos);
}

static void testInputAndCrud(System& system) {
    const auto empty = runMenu(system, "7\n1\n2\n0\n3\n4\n0\n0\n");
    expect(empty, "Books: 0");
    expect(empty, "No active books at or below that stock level.");
    expect(empty, "No pending orders.");
    expect(empty, "No transactions to display.");

    const auto suppliers = runMenu(system,
        "1oops\n999999999999999999999\n3\n6\n"
        "1\n0\n10\n  \nSupplier, Inc\nLocal Supplier\n5550100\nMain Street\n"
        "1\n10\n4\n10\n0\n0\n");
    expect(suppliers, "Enter a whole number from 0 to 7.");
    expect(suppliers, "No active suppliers to display.");
    expect(suppliers, "Enter text without commas.");
    expect(suppliers, "A record with that ID already exists.");
    expect(suppliers, "Name: Local Supplier");
    assert(system.suppliers.getCount() == 1);

    const auto customers = runMenu(system,
        "2\n1\n20\nAmir Khan\n5550200\nOak Road\n"
        "3\n20\n6\n2\n20\nAmir Khan\n5550201\nPine Road\n1\n5\n0\n0\n");
    expect(customers, "No active customers to display.");
    expect(customers, "Phone: 5550201");
    assert(system.customers.searchCustomer(20)->getActive());

    runMenu(system, "4\n1\n30\nSam Ali\n");
    assert(system.employees.getCount() == 0);
    const auto employees = runMenu(system, "4\n1\n30\nSam Ali\nClerk\n5550300\n4\n30\n0\n0\n");
    expect(employees, "Role: Clerk");
    assert(system.employees.getCount() == 1);

    const auto books = runMenu(system,
        "1\n1\n11\nZeta Book\nAuthor One\nFiction\nNaN\n-5\n10.25\n2\n10\n"
        "1\n12\nAlpha Book\nAuthor Two\nHistory\n5\n1\n10\n"
        "5\nAlpha Book\n2\n12\nAlpha Book\nAuthor Two\nHistory\n6\n1\n10\n1\n0\n0\n");
    expect(books, "Enter a non-negative price.");
    expect(books, "Book updated.");
    expect(books, "Title: Alpha Book");
    assert(system.books.searchByID(11)->getStockQuantity() == 2);
    assert(system.books.searchByID(12)->getPrice() == 6);

    for (const char* menu : {"1\n7\n0\n0\n", "1\n8\n0\n0\n"}) {
        const auto sorted = runMenu(system, menu);
        expect(sorted, "Title: Zeta Book");
        assert(sorted.find("Title: Alpha Book") < sorted.find("Title: Zeta Book"));
    }
}

static void testOrdersTransactionsAndReports(System& system) {
    const auto orders = runMenu(system,
        "5\n1\n9\n20\n11\n4\n29-02-2028\n2028-02-29\n"
        "1\n8\n20\n12\n1\n2028-02-29\n"
        "1\n7\n20\n11\n10\n2028-02-29\n3\n7\n"
        "2\n9\n11\n4\n2028-02-29\n6\n2028-03-01\n30\n0\n"
        "1\n3\n11\n0\n0\n");
    expect(orders, "Enter a valid date in YYYY-MM-DD format.");
    expect(orders, "Order updated.");
    expect(orders, "Order 9 could not be fulfilled.");
    expect(orders, "Cannot delete a book with pending orders.");
    assert(system.orders.searchOrder(8)->isPending());
    assert(system.transactions.getCount() == 0);

    const auto pending = runMenu(system, "7\n3\n0\n0\n");
    expect(pending, "Order ID: 8");
    assert(pending.find("Order ID: 9") < pending.find("Order ID: 8"));
    assert(pending.find("Order ID: 7") == std::string::npos);

    const auto transactions = runMenu(system,
        "6\n1\n11\n20\n4\n"
        "2\n11\n10\n2147483647\n2028-03-01\n0\n6\n"
        "2\n11\n10\n3\n2028-03-01\n0\n6\n"
        "1\n11\n20\n1\n2028-03-01,extra\n2028-03-01\n30\n0\n"
        "5\n6\n2028-03-02\n30\n0\n0\n");
    expect(transactions, "Insufficient stock. Available: 2");
    expect(transactions, "Restock rejected.");
    expect(transactions, "Restock recorded.");
    expect(transactions, "Enter a valid date in YYYY-MM-DD format.");
    expect(transactions, "Sale recorded.");
    expect(transactions, "Orders completed: 2");
    assert(system.books.searchByID(11)->getStockQuantity() == 0);
    assert(system.books.searchByID(12)->getStockQuantity() == 0);
    assert(system.orders.searchOrder(7)->getStatus() == OrderStatus::Cancelled);
    assert(system.transactions.getCount() == 4);
    assert(system.transactions.searchTransaction(1)->getTotalAmount() == 18.00);
    assert(system.transactions.searchTransaction(2)->getTotalAmount() == 10.25);
    assert(system.transactions.searchTransaction(3)->getOrderId() == 9);
    assert(system.transactions.searchTransaction(4)->getOrderId() == 8);

    const auto reports = runMenu(system, "7\n1\n2\n0\n3\n4\n0\n0\n");
    expect(reports, "Pending: 0\n  Completed: 2\n  Cancelled: 1");
    expect(reports, "Transactions: 4");
    expect(reports, "11 | Zeta Book | Stock: 0");
    expect(reports, "12 | Alpha Book | Stock: 0");
    expect(reports, "No pending orders.");
    expect(reports, "Transaction ID: 1");
    assert(reports.find("Transaction ID: 4") < reports.find("Transaction ID: 1"));

    const auto byDate = runMenu(system, "6\n5\n2028-03-02\n5\n2028-01-01\n0\n0\n");
    expect(byDate, "Transaction ID: 3");
    expect(byDate, "No transactions on 2028-01-01.");
    assert(byDate.find("Transaction ID: 4") < byDate.find("Transaction ID: 3"));
    assert(byDate.find("Transaction ID: 1") == std::string::npos);
    const auto byId = runMenu(system, "6\n4\n2\n4\n8\n0\n0\n");
    expect(byId, "Total Amount: 10.25");
    expect(byId, "Transaction not found.");

    const auto deletion = runMenu(system, "1\n3\n11\n0\n0\n");
    expect(deletion, "Book deleted.");
    assert(system.books.searchByID(11) == nullptr);
    assert(system.transactions.searchTransaction(3)->getBookId() == 11);
}

int main() {
    System system;
    testInputAndCrud(system);
    testOrdersTransactionsAndReports(system);
}
