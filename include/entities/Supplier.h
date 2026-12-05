/*
 * Phase: 3 - Entity Classes
 *
 * Supplier Entity Contract
 * ========================
 *
 * Purpose:
 * - Represent one supplier record.
 *
 * Private data:
 * - int supplierId
 * - std::string name
 * - std::string phone
 * - std::string address
 * - bool active
 *
 * Suggested public ADT:
 * - Supplier()
 * - Supplier(int supplierId, const std::string& name,
 *            const std::string& phone, const std::string& address,
 *            bool active)
 * - getSupplierId(), getName(), getPhone(), getAddress(), isActive()
 * - setSupplierId(int), setName(...), setPhone(...),
 *   setAddress(...), setActive(bool)
 * - bool isValid() const
 * - void display() const
 * - std::string toCsvRow() const
 * - bool fromCsvRow(const std::string& row)
 *
 * Required behaviour:
 * - Supplier ID must be positive.
 * - Name and address must not be empty.
 * - Phone must not be empty.
 * - isValid() must validate all required fields.
 * - Active status controls whether normal restocking workflows may use the supplier.
 */

#pragma once
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

class Supplier {
private:
    int supplierId;
    string name;
    string phone;
    string address;
    bool active;

public:
    Supplier(): supplierId(0), name(""), phone(""), address(""), active(false) {}
    Supplier(int supplierId, const string& name, const string& phone,
        const string& address, bool active)
        : supplierId(supplierId), name(name), phone(phone), address(address), active(active) {}

    int getSupplierId() const {
        return supplierId;
    }
    string getName() const {
        return name;
    }
    string getPhone() const {
        return phone;
    }
    string getAddress() const {
        return address;
    }
    bool isActive() const {
        return active;
    }

    void setSupplierId(int id) {
        if (id <= 0) {
            cout << "ID must be positive!" << endl;
            return;
        }
        supplierId = id;
    }
    void setName(string name) {
        if (name.empty()) {
            cout << "Name can not be empty" << endl;
            return;
        }
        this->name = name;
    }
    void setPhone(string phone) {
        if (phone.empty()) {
            cout << "Phone can not be empty" << endl;
            return;
        }
        this->phone = phone;
    }
    void setAddress(string address) {
        if (address.empty()) {
            cout << "Address can not be empty" << endl;
            return;
        }
        this->address = address;
    }
    void setActive(bool active) {
        this->active = active;
    }

    bool isValid() const {
        return supplierId > 0 &&
            !name.empty() &&
            !phone.empty() &&
            !address.empty();
    }

    void display() const {
        cout << "Supplier ID: " << supplierId << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
        cout << "Active: " << (active ? "Yes" : "No") << endl;
    }

    string toCsvRow() const {
        return to_string(supplierId) + "," + name + "," + phone + "," +
            address + "," + (active ? "1" : "0");
    }

    bool fromCsvRow(const string& row) {
        if (row.empty() || row.back() == ',') {
            return false;
        }

        stringstream ss(row);
        int parsedId = 0;
        string parsedName, parsedPhone, parsedAddress;
        bool parsedActive = false;

        string field;
        int fieldIndex = 0;
        while (getline(ss, field, ',')) {
            switch (fieldIndex) {
                case 0: {
                    size_t length;
                    try {
                        parsedId = stoi(field, &length);
                    } catch (const logic_error&) {
                        return false;
                    }
                    if (length != field.size()) {
                        return false;
                    }
                    break;
                }
                case 1:
                    parsedName = field;
                    break;
                case 2:
                    parsedPhone = field;
                    break;
                case 3:
                    parsedAddress = field;
                    break;
                case 4:
                    if (field != "0" && field != "1") {
                        return false;
                    }
                    parsedActive = field == "1";
                    break;
            }
            ++fieldIndex;
        }

        if (fieldIndex != 5) {
            cout << "Number of fields mismatch!" << endl;
            return false;
        }

        Supplier parsedSupplier(parsedId, parsedName, parsedPhone, parsedAddress, parsedActive);
        if (!parsedSupplier.isValid()) {
            return false;
        }

        *this = parsedSupplier;
        return true;
    }
};
