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
 * - Visit an empty list and a populated list.
 * - Verify node cleanup through repeated insert/delete cycles.
 *
 * Tests should be independent and compile separately before integration.
 */


#include <iostream>
#include <cassert>
#include "../include/data_structures/LinkedList.h"

using namespace std;

int main()
{
    LinkedList<int> list;
    auto find = [&list](int value) {
        return list.findIf([value](int current) { return current == value; });
    };
    auto erase = [&list](int value) {
        return list.eraseIf([value](int current) { return current == value; });
    };

    assert(list.isEmpty());
    assert(list.getSize() == 0);
    assert(find(10) == nullptr);
    assert(!erase(10));
    list.forEach([](int) { assert(false); });

    cout << "Test 1 Passed: Empty list\n";

    list.insertAtBeginning(10);
    list.insertAtEnd(20);
    list.insertAtBeginning(30);
    list.insertAtEnd(40);

    assert(list.getSize() == 4);
    assert(!list.isEmpty());

    cout << "Test 2 Passed: Insertions\n";

    assert(find(10) != nullptr);
    assert(find(20) != nullptr);
    assert(find(999) == nullptr);

    cout << "Test 3 Passed: Searching\n";

    const int expected[] = {30, 10, 20, 40};
    int index = 0;
    list.forEach([&](int value) {
        assert(index < 4);
        assert(value == expected[index]);
        ++index;
    });
    assert(index == 4);

    assert(erase(30));
    assert(find(30) == nullptr);

    cout << "Test 4 Passed: Delete head\n";

    
    assert(erase(20));
    assert(find(20) == nullptr);

    cout << "Test 5 Passed: Delete middle\n";

    assert(erase(40));
    assert(find(40) == nullptr);

    cout << "Test 6 Passed: Delete tail\n";

    assert(!erase(999));

    cout << "Test 7 Passed: Delete missing key\n";

    assert(erase(10));
    assert(list.isEmpty());
    assert(list.getSize() == 0);

    cout << "Test 8 Passed: Delete all nodes\n";

    for (int i = 1; i <= 100; i++)
    {
        list.insertAtEnd(i);

        assert(list.getSize() == 1);
        assert(erase(i));

        assert(list.isEmpty());
    }

    cout << "Test 9 Passed: Repeated insert/delete cycles\n";

    cout << "\nALL LINKED LIST TESTS PASSED!\n";

    return 0;
}
