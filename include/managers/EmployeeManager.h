/*
 * Phase: 5 - Other CRUD Managers
 *
 * Employee Manager Contract
 * =========================
 *
 * Internal Storage:
 * - Primary storage: Linked List owning Employee records (e.g. LinkedList<Employee>).
 *
 * Suggested public ADT:
 * - bool addEmployee(const Employee& employee)
 * - bool updateEmployee(int employeeId, const Employee& updated)
 * - bool deleteEmployee(int employeeId) // Deletion policy: set active = false (soft delete)
 * - Employee* searchEmployee(int employeeId)
 * - void displayAll() const
 * - void displayActiveOnly() const
 * - int getCount() const
 *
 * Responsibilities:
 * - Validate employee fields (positive ID, non-empty fullName/role, valid phone) before insertion.
 * - Reject duplicate employee IDs.
 * - Preserve active/inactive state; active status controls whether an employee can handle transactions.
 * - Provide clean access for File Manager to save/load employee records.
 */

#pragma once
#include "../data_structures/LinkedList.h"
#include "../entities/Employee.h"

class EmployeeManager {
private:
    LinkedList<Employee> employees;

public:
    bool addEmployee(const Employee& employee) {
        if (!employee.isValid() || searchEmployee(employee.getEmployeeId()) != nullptr) {
            return false;
        }

        employees.insertAtEnd(employee);
        return true;
    }

    bool updateEmployee(int employeeId, const Employee& updated) {
        Employee* existing = searchEmployee(employeeId);
        if (existing == nullptr || !updated.isValid()) {
            return false;
        }
        if (updated.getEmployeeId() != employeeId) {
            return false;
        }

        *existing = updated;
        return true;
    }

    bool deleteEmployee(int employeeId) {
        Employee* existing = searchEmployee(employeeId);
        if (existing == nullptr) {
            return false;
        }

        existing->setActive(false);
        return true;
    }
    Employee* searchEmployee(int employeeId) {
        return employees.findIf([employeeId](const Employee& employee) {
            return employee.getEmployeeId() == employeeId;
        });
    }
    void displayAll() const {
        employees.forEach([](const Employee& employee) {
            employee.display();
        });
    }
    void displayActiveOnly() const {
        bool found = false;
        employees.forEach([&found](const Employee& employee) {
            if (employee.isActive()) {
                employee.display();
                found = true;
            }
        });
        if (!found) {
            std::cout << "No active employees to display.\n";
        }
    }
    int getCount() const {
        return employees.getSize();
    }

    const LinkedList<Employee>& getEmployees() const {
        return employees;
    }
};
