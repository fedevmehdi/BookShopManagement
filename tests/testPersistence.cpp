// Phase 7 - Save and restore the system in an isolated data directory.
#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "services/ConsoleMenu.h"

namespace fs = std::filesystem;

static void testRoundTrip(const FileManager& files, const fs::path& directory) {
    const std::string date = "2028-02-29";
    System original;
    assert(files.loadAll(original));
    assert(original.books.getBooks().isEmpty());

    std::istringstream input("3\n1\n10\nSupplier\n5550200\nAddress\n");
    std::ostringstream output;
    auto* previous = std::cout.rdbuf(output.rdbuf());
    ConsoleMenu(original, input, &files).run();
    std::cout.rdbuf(previous);
    assert(output.str().find("Record added.") != std::string::npos);
    System afterMenuSave;
    assert(files.loadAll(afterMenuSave));
    assert(afterMenuSave.suppliers.searchSupplier(10) != nullptr);

    assert(original.customers.addCustomer(Customer(20, "Customer", "5550100", "Address", true)));
    assert(original.employees.addEmployee(Employee(30, "Employee", "Clerk", "5550300", true)));
    assert(original.books.add(Book(1, "Book One", "Author", "Fiction", 12.50, 4, 10, true)));
    assert(original.books.add(Book(12, "Book Two", "Author", "Fiction", 5, 2, 10, true)));
    assert(original.orders.createOrder(Order(9, 20, 1, 6, date, OrderStatus::Pending)));
    assert(original.orders.createOrder(Order(4, 20, 12, 1, date, OrderStatus::Pending)));
    assert(original.orders.createOrder(Order(7, 20, 1, 1, date, OrderStatus::Pending)));
    assert(original.orders.cancelOrder(7));
    assert(original.transactions.recordSale(date, 1, 20, 30, 1));
    assert(original.transactions.recordRestock(date, 1, 10, 30, 2, 6));
    assert(files.saveAll(original));

    System restored;
    assert(files.loadAll(restored));
    assert(restored.customers.searchCustomer(20) != nullptr);
    assert(restored.employees.searchEmployee(30) != nullptr);
    assert(restored.books.searchByID(1)->getStockQuantity() == 5);
    assert(restored.books.searchByID(12)->getStockQuantity() == 2);
    assert(!restored.books.add(Book(12, "Duplicate", "Author", "Fiction", 5, 1, 10, true)));
    assert(restored.orders.searchOrder(7)->getStatus() == OrderStatus::Cancelled);
    assert(restored.orders.firstPendingOrder()->getOrderId() == 9);
    assert(restored.orders.processPendingOrders(restored.transactions, date, 30) == 0);

    std::ifstream queueFile(directory / "pending_queue.csv");
    std::string queueRow;
    assert(std::getline(queueFile, queueRow) && queueRow == "9");
    assert(std::getline(queueFile, queueRow) && queueRow == "4");
    assert(!std::getline(queueFile, queueRow));
    queueFile.close();

    int expectedId = 2;
    restored.transactions.forEachTransaction([&](const Transaction& transaction) {
        assert(transaction.getTransactionId() == expectedId--);
    });
    assert(expectedId == 0);
    assert(restored.transactions.recordRestock(date, 1, 10, 30, 1, 6));
    assert(restored.orders.processPendingOrders(restored.transactions, date, 30) == 2);
    assert(restored.transactions.searchTransaction(4)->getOrderId() == 9);
    assert(restored.transactions.searchTransaction(5)->getOrderId() == 4);
    assert(files.saveAll(restored));

    System restarted;
    assert(files.loadAll(restarted));
    assert(restarted.orders.firstPendingOrder() == nullptr);
    assert(restarted.orders.searchOrder(9)->getStatus() == OrderStatus::Completed);
    assert(restarted.books.searchByID(1)->getStockQuantity() == 0);
    assert(restarted.books.searchByID(12)->getStockQuantity() == 1);
    assert(restarted.transactions.getCount() == 5);
}

static void testMalformedDate(const FileManager& files, const fs::path& directory) {
    const auto ordersPath = directory / "orders.csv";
    std::ofstream orders(ordersPath, std::ios::trunc);
    orders << "9,20,1,1,2026/02/28,1\n";
    orders.close();
    assert(orders);

    System restored;
    std::ostringstream error;
    auto* previous = std::cerr.rdbuf(error.rdbuf());
    const bool loaded = files.loadAll(restored);
    std::cerr.rdbuf(previous);
    assert(!loaded);
    assert(error.str().find("orders.csv on line 1") != std::string::npos);
}

int main() {
    const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto directory = fs::temp_directory_path() / ("bookshop-persistence-" + std::to_string(timestamp));
    if (!fs::create_directory(directory)) {
        return 1;
    }
    const FileManager files(directory.string());
    testRoundTrip(files, directory);
    testMalformedDate(files, directory);
    for (const auto& entry : fs::directory_iterator(directory)) {
        fs::remove(entry.path());
    }
    fs::remove(directory);
}
