/*
 * Phase: 5 - Other CRUD Managers
 *
 * Customer Manager Contract
 * =========================
 *
 * Internal Storage:
 * - Primary storage: Linked List owning Customer records (e.g. LinkedList<Customer>).
 *
 * Suggested public ADT:
 * - bool addCustomer(const Customer& customer)
 * - bool updateCustomer(int customerId, const Customer& updated)
 * - bool deleteCustomer(int customerId) // Deletion policy: set active = false (soft delete)
 * - Customer* searchCustomer(int customerId)
 * - void displayAll() const
 * - void displayActiveOnly() const
 * - int getCount() const
 *
 * Responsibilities:
 * - Validate customer fields (positive ID, non-empty name/address, valid phone) before insertion.
 * - Reject duplicate customer IDs.
 * - Preserve active/inactive state; active status controls whether new orders can be placed.
 * - Provide clean access for File Manager to save/load customer records.
 */

#pragma once
#include "../data_structures/LinkedList.h"
#include "../entities/Customer.h"

class CustomerManager {
private:
    LinkedList<Customer> customers;

public:
    void insertCustomer(const Customer& customer) {
        addCustomer(customer);
    }

    bool addCustomer(const Customer& customer) {
        if (!customer.isValid() || searchCustomer(customer.getCustomerId()) != nullptr) {
            return false;
        }

        customers.insertAtEnd(customer);
        return true;
    }

    bool updateCustomer(int customerId, const Customer& updated) {
        Customer* existing = searchCustomer(customerId);
        if (existing == nullptr || !updated.isValid()) {
            return false;
        }
        if (updated.getCustomerId() != customerId) {
            return false;
        }

        *existing = updated;
        return true;
    }

    bool deleteCustomer(int customerId) {
        Customer* existing = searchCustomer(customerId);
        if (existing == nullptr) {
            return false;
        }

        existing->setActive(false);
        return true;
    }

    Customer* searchCustomer(int customerId) {
        return customers.findIf([customerId](const Customer& customer) {
            return customer.getCustomerId() == customerId;
        });
    }

    void displayAll() const {
        customers.forEach([](const Customer& customer) {
            customer.display();
        });
    }

    void displayActiveOnly() const {
        bool found = false;
        customers.forEach([&found](const Customer& customer) {
            if (customer.getActive()) {
                customer.display();
                found = true;
            }
        });
        if (!found) {
            std::cout << "No active customers to display.\n";
        }
    }
    
    int getCount() const {
        return customers.getSize();
    }

    const LinkedList<Customer>& getCustomers() const {
        return customers;
    }
};
