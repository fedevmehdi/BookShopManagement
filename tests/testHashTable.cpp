/*
 * Phase: 2 - Data Structures
 *
 * Hash Table independent tests
 * ============================
 *
 * Required cases:
 * - Empty table search and display.
 * - Insert at an empty bucket.
 * - Insert multiple entries.
 * - Force collisions into the same bucket.
 * - Search existing and missing keys.
 * - Reject duplicate keys.
 * - Remove a key from a collision chain.
 * - Search after removal.
 * - Remove the final entry in a chain.
 * - Repeated insert/remove cycles.
 *
 * Requirement:
 * - Removing table entries must not delete referenced data.
 */

#include <iostream>
#include "../include/data_structures/HashTable.h"

using namespace std;

int main() {

    HashTable table;

    // Create Book objects separately
    Book b1(11, "Book One", "Author A", "Fiction", 500, 10, 1, true);
    Book b2(22, "Book Two", "Author B", "Science", 600, 5, 2, true);
    Book b3(33, "Book Three", "Author C", "History", 700, 8, 3, true);
    Book b4(44, "Book Four", "Author D", "Math", 400, 6, 4, true);

    cout << "===== HASH TABLE TESTS =====\n\n";

    // Test 1: Empty table
    cout << "Test 1: Empty table\n";
    cout << "Is empty: " << table.isEmpty() << endl;
    cout << "Search 11: "
         << (table.search(11) == nullptr ? "Not found" : "Found") << endl;

    // Test 2: Insert into empty bucket
    cout << "\nTest 2: Insert one book\n";
    cout << "Insert 11: " << table.insert(11, &b1) << endl;

    // Test 3: Multiple entries and collisions
    cout << "\nTest 3: Insert colliding keys\n";
    cout << "Insert 22: " << table.insert(22, &b2) << endl;
    cout << "Insert 33: " << table.insert(33, &b3) << endl;

    cout << "\nHash Table:\n";
    table.display();

    // Test 4: Search existing and missing keys
    cout << "\nTest 4: Search\n";
    cout << "Search 22: "
         << (table.search(22) == &b2 ? "Passed" : "Failed") << endl;

    cout << "Search 99: "
         << (table.search(99) == nullptr ? "Passed" : "Failed") << endl;

    // Test 5: Reject duplicate key
    cout << "\nTest 5: Duplicate key\n";
    cout << "Insert duplicate 22: "
         << table.insert(22, &b4) << endl;

    // Test 6: Remove from collision chain
    cout << "\nTest 6: Remove 22\n";
    cout << "Remove 22: " << table.remove(22) << endl;

    // Test 7: Search after removal
    cout << "Search 22 after removal: "
         << (table.search(22) == nullptr ? "Passed" : "Failed") << endl;

    // Test 8: Remove remaining entries
    cout << "\nTest 8: Remove 33 and 11\n";
    cout << "Remove 33: " << table.remove(33) << endl;
    cout << "Remove 11: " << table.remove(11) << endl;

    cout << "Is empty: " << table.isEmpty() << endl;

    // Test 9: Repeated insert/remove
    cout << "\nTest 9: Repeated cycles\n";
    for (int i = 0; i < 3; i++) {
        table.insert(44, &b4);
        table.remove(44);
    }

    cout << "Is empty after cycles: " << table.isEmpty() << endl;

    // Test 10: Book ownership
    cout << "\nTest 10: Book still exists after removal\n";
    cout << "Book title: " << b2.getTitle() << endl;
    // Test 11: Remove middle and tail nodes
cout << "\nTest 11: Remove middle and tail\n";

HashTable chainTest;

Book b5(55, "Book Five", "Author E", "Fiction", 500, 5, 1, true);
Book b6(66, "Book Six", "Author F", "Science", 600, 6, 2, true);
Book b7(77, "Book Seven", "Author G", "History", 700, 7, 3, true);

chainTest.insert(55, &b5);
chainTest.insert(66, &b6);
chainTest.insert(77, &b7);

cout << "Initial chain:\n";
chainTest.display();

// Chain: 77 -> 66 -> 55

cout << "\nRemove middle node (66): "
     << chainTest.remove(66) << endl;

cout << "Remove tail node (55): "
     << chainTest.remove(55) << endl;

cout << "Remaining chain:\n";
chainTest.display();

cout << "Search 77: "
     << (chainTest.search(77) == &b7 ? "Passed" : "Failed") << endl;

    cout << "\n===== TESTS COMPLETED =====\n";

    return 0;
}
