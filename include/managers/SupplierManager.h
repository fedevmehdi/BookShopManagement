/*
 * Phase: 5 - Other CRUD Managers
 *
 * Supplier Manager Contract
 * =========================
 *
 * Internal Storage:
 * - Primary storage: Linked List owning Supplier records (e.g. LinkedList<Supplier>).
 *
 * Suggested public ADT:
 * - bool addSupplier(const Supplier& supplier)
 * - bool updateSupplier(int supplierId, const Supplier& updated)
 * - bool deleteSupplier(int supplierId) // Deletion policy: set active = false (soft delete)
 * - Supplier* searchSupplier(int supplierId)
 * - void displayAll() const
 * - void displayActiveOnly() const
 * - int getCount() const
 *
 * Responsibilities:
 * - Validate supplier fields (positive ID, non-empty name/address, valid phone) before insertion.
 * - Reject duplicate supplier IDs.
 * - Preserve active/inactive state; active status controls whether restocking can use this supplier.
 * - Provide clean access for File Manager to save/load supplier records.
 */

#pragma once
#include "../data_structures/LinkedList.h"
#include "../entities/Supplier.h"

class SupplierManager {
private:
    LinkedList<Supplier> suppliers;

public:
    SupplierManager(){};
    // Disable copy constructor
    SupplierManager(const SupplierManager&) = delete;
    // Disable assignment constructor
    SupplierManager& operator=(const SupplierManager&) = delete;

    bool addSupplier(const Supplier& supplier) {
        if (!supplier.isValid() || searchSupplier(supplier.getSupplierId()) != nullptr) {
            return false;
        }

        suppliers.insertAtBeginning(supplier);
        return true;
    }

    bool updateSupplier(int supplierId, const Supplier& updated) {
        Supplier* existing = searchSupplier(supplierId);
        if (existing == nullptr || !updated.isValid()) {
            return false;
        }
        if (updated.getSupplierId() != supplierId) {
            return false;
        }

        *existing = updated;
        return true;
    }

    bool deleteSupplier(int supplierId) {
        Supplier* existing = searchSupplier(supplierId);
        if (existing == nullptr) {
            return false;
        }

        existing->setActive(false);
        return true;
    }
    
    Supplier* searchSupplier(int supplierId) {
        return suppliers.findIf([supplierId](const Supplier& supplier) {
            return supplier.getSupplierId() == supplierId;
        });
    }

    const Supplier* searchSupplier(int supplierId) const {
        return suppliers.findIf([supplierId](const Supplier& supplier) {
            return supplier.getSupplierId() == supplierId;
        });
    }

    void displayAll() const {
        suppliers.forEach([](const Supplier& supplier) {
            supplier.display();
        });
    }
    void displayActiveOnly() const {
        bool found = false;
        suppliers.forEach([&found](const Supplier& supplier) {
            if (supplier.isActive()) {
                supplier.display();
                found = true;
            }
        });
        if (!found) {
            std::cout << "No active suppliers to display.\n";
        }
    }
    int getCount() const {
        return suppliers.getSize();
    }

    const LinkedList<Supplier>& getSuppliers() const {
        return suppliers;
    }
};
