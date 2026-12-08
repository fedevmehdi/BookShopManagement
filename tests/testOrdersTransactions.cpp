/*
 * Phase: 6 - Orders and Transactions
 *
 * Test FIFO, cancellation, insufficient stock, stock reduction/increase,
 * pending-order processing, transaction recording, and history search.
 */

#include <cassert>
#include "managers/OrderManager.h"
#include "managers/TransactionManager.h"

int main() {
    CustomerManager customers;
    SupplierManager suppliers;
    EmployeeManager employees;
    OrderManager orders(customers);
    BookManager books(suppliers, orders);
    TransactionManager transactions(books, customers, suppliers, employees);

    const std::string orderDate = "2026-12-08";
    const std::string saleDate = "2026-12-09";
    assert(customers.addCustomer(Customer(1, "Customer", "5550100", "Address", true)));
    assert(suppliers.addSupplier(Supplier(1, "Supplier", "5550200", "Address", true)));
    books.add(Book(1, "First Book", "Author", "Fiction", 2.50, 3, 1, true));
    books.add(Book(2, "Second Book", "Author", "Fiction", 5.00, 1, 1, true));

    assert(orders.createOrder(Order(30, 1, 1, 100, orderDate, OrderStatus::Pending)));
    assert(orders.createOrder(Order(20, 1, 1, 4, orderDate, OrderStatus::Pending)));
    assert(orders.createOrder(Order(10, 1, 2, 1, orderDate, OrderStatus::Pending)));
    assert(!orders.updateOrder(20, Order(20, 99, 1, 5, orderDate, OrderStatus::Pending)));
    assert(!orders.updateOrder(20, Order(20, 1, 1, 5, orderDate, OrderStatus::Completed)));
    assert(orders.searchOrder(20)->getCustomerId() == 1);
    assert(orders.searchOrder(20)->getQuantity() == 4);
    assert(orders.updateOrder(20, Order(20, 1, 1, 5, orderDate, OrderStatus::Pending)));
    assert(orders.cancelOrder(30));

    assert(orders.processPendingOrders(transactions, saleDate) == 0);
    assert(orders.searchOrder(20)->isPending());
    assert(orders.searchOrder(10)->isPending());
    assert(books.searchByID(1)->getStockQuantity() == 3);
    assert(books.searchByID(2)->getStockQuantity() == 1);
    assert(transactions.searchTransaction(1) == nullptr);

    const Transaction restock(10, "Restock", saleDate, 1, 0, 1, 0, 2, 2.50, 5.00, 0);
    assert(transactions.recordTransaction(restock));
    assert(orders.processPendingOrders(transactions, saleDate, 99) == 0);
    assert(orders.searchOrder(20)->isPending());
    assert(books.searchByID(1)->getStockQuantity() == 5);
    assert(transactions.searchTransaction(11) == nullptr);

    assert(orders.processPendingOrders(transactions, saleDate) == 2);
    assert(orders.searchOrder(30)->getStatus() == OrderStatus::Cancelled);
    assert(orders.searchOrder(20)->getStatus() == OrderStatus::Completed);
    assert(orders.searchOrder(10)->getStatus() == OrderStatus::Completed);
    assert(books.searchByID(1)->getStockQuantity() == 0);
    assert(books.searchByID(2)->getStockQuantity() == 0);

    const Transaction* firstSale = transactions.searchTransaction(11);
    const Transaction* secondSale = transactions.searchTransaction(12);
    assert(firstSale != nullptr && firstSale->getOrderId() == 20);
    assert(firstSale->getTransactionType() == "Sale" && firstSale->getDate() == saleDate);
    assert(firstSale->getTotalAmount() == 12.50);
    assert(secondSale != nullptr && secondSale->getOrderId() == 10);
    assert(orders.processPendingOrders(transactions, saleDate) == 0);
    assert(transactions.searchTransaction(13) == nullptr);
}
