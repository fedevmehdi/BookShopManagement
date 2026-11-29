/*
 * Phase: 2 - Data Structures
 *
 * Linked List independent tests
 * =============================
 *
 * Required cases:
 * - Empty list: isEmpty and getSize.
 * - First insertion at beginning and at end.
 * - Multiple insertions at beginning and end.
 * - Search for existing and missing elements.
 * - Delete from the head, middle, and tail.
 * - Delete a missing key.
 * - Delete all nodes and verify empty state.
 * - Display an empty list and a populated list.
 * - Verify node cleanup through repeated insert/delete cycles.
 *
 * Tests should be independent and compile separately before integration.
 */

/*
 * Phase: 2 - Data Structures
 *
 * Linked List independent tests
 */

#include <iostream>
#include <cassert>
#include "../include/data_structures/LinkedList.h"

using namespace std;

// Helper function to create valid Book objects
Book createBook(int id)
{
    Book book;

    book.setBookId(id);
    book.setTitle("Book");
    book.setAuthor("Author");
    book.setCategory("Fiction");
    book.setPrice(500);
    book.setStockQuantity(10);
    book.setSupplierId(1);

    return book;
}

int main()
{
    LinkedList list;

    // Test 1: Empty list
    assert(list.isEmpty());
    assert(list.getSize() == 0);
    list.display();

    cout << "Test 1 Passed: Empty list\n";

    // Test 2: Insert at beginning and end
    Book b1 = createBook(10);
    Book b2 = createBook(20);
    Book b3 = createBook(30);
    Book b4 = createBook(40);

    list.insertAtBeginning(b1);
    list.insertAtEnd(b2);
    list.insertAtBeginning(b3);
    list.insertAtEnd(b4);

    assert(list.getSize() == 4);
    assert(!list.isEmpty());

    cout << "Test 2 Passed: Insertions\n";

    // Test 3: Search existing and missing books
    assert(list.search(10) != nullptr);
    assert(list.search(20) != nullptr);
    assert(list.search(999) == nullptr);

    cout << "Test 3 Passed: Searching\n";

    // Test 4: Display populated list
    list.display();

    // Test 5: Delete head
    assert(list.deleteNode(30));
    assert(list.search(30) == nullptr);

    cout << "Test 4 Passed: Delete head\n";

    // Test 6: Delete middle
    assert(list.deleteNode(20));
    assert(list.search(20) == nullptr);

    cout << "Test 5 Passed: Delete middle\n";

    // Test 7: Delete tail
    assert(list.deleteNode(40));
    assert(list.search(40) == nullptr);

    cout << "Test 6 Passed: Delete tail\n";

    // Test 8: Delete missing key
    assert(!list.deleteNode(999));

    cout << "Test 7 Passed: Delete missing key\n";

    // Test 9: Delete remaining node
    assert(list.deleteNode(10));
    assert(list.isEmpty());
    assert(list.getSize() == 0);

    cout << "Test 8 Passed: Delete all nodes\n";

    // Test 10: Repeated insertion and deletion
    for (int i = 1; i <= 100; i++)
    {
        Book temp = createBook(i);
        list.insertAtEnd(temp);

        assert(list.getSize() == 1);
        assert(list.deleteNode(i));

        assert(list.isEmpty());
    }

    cout << "Test 9 Passed: Repeated insert/delete cycles\n";

    // Test 11: Display empty list
    list.display();

    cout << "\nALL LINKED LIST TESTS PASSED!\n";

    return 0;
}
