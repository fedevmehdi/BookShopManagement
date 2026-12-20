// Phase 5 - Customer, supplier, and employee CRUD.
#include <cassert>

#include "managers/CustomerManager.h"
#include "managers/EmployeeManager.h"
#include "managers/SupplierManager.h"

static void testCustomers() {
    CustomerManager customers;
    const Customer customer(1, "Customer", "5550100", "Address", true);
    const Customer updated(1, "Customer", "5550101", "New address", true);
    assert(customers.searchCustomer(1) == nullptr);
    assert(!customers.updateCustomer(1, updated));
    assert(customers.addCustomer(customer));
    assert(!customers.addCustomer(customer));
    assert(customers.updateCustomer(1, updated));
    assert(customers.searchCustomer(1)->getPhone() == "5550101");
    assert(!customers.deleteCustomer(2));
    assert(customers.deleteCustomer(1));
    assert(!customers.searchCustomer(1)->getActive());
    assert(customers.getCount() == 1);
}

static void testSuppliers() {
    SupplierManager suppliers;
    const Supplier supplier(1, "Supplier", "5550200", "Address", true);
    const Supplier updated(1, "New supplier", "5550200", "Address", true);
    assert(suppliers.searchSupplier(1) == nullptr);
    assert(!suppliers.updateSupplier(1, updated));
    assert(suppliers.addSupplier(supplier));
    assert(!suppliers.addSupplier(supplier));
    assert(suppliers.updateSupplier(1, updated));
    assert(suppliers.searchSupplier(1)->getName() == "New supplier");
    assert(!suppliers.deleteSupplier(2));
    assert(suppliers.deleteSupplier(1));
    assert(!suppliers.searchSupplier(1)->isActive());
    assert(suppliers.getCount() == 1);
}

static void testEmployees() {
    EmployeeManager employees;
    const Employee employee(1, "Employee", "Clerk", "5550300", true);
    const Employee updated(1, "Employee", "Manager", "5550300", true);
    assert(employees.searchEmployee(1) == nullptr);
    assert(!employees.updateEmployee(1, updated));
    assert(employees.addEmployee(employee));
    assert(!employees.addEmployee(employee));
    assert(employees.updateEmployee(1, updated));
    assert(employees.searchEmployee(1)->getRole() == "Manager");
    assert(!employees.deleteEmployee(2));
    assert(employees.deleteEmployee(1));
    assert(!employees.searchEmployee(1)->isActive());
    assert(employees.getCount() == 1);
}

int main() {
    testCustomers();
    testSuppliers();
    testEmployees();
}
