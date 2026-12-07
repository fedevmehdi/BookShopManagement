/*
 * Phase: 2 - Data Structures
 *
 * Sorting and Searching independent tests
 * =======================================
 *
 * Required cases:
 * - Empty and one-element arrays.
 * - Already sorted arrays.
 * - Reverse-ordered arrays.
 * - Random-order arrays.
 * - Equal titles or prices where relevant.
 * - Linear Search existing and missing keys.
 * - Binary Search existing and missing keys.
 * - Binary Search on correctly sorted ID data.
 * - Verify sorting leaves the primary Linked List order unchanged.
 *
 * Restrictions:
 * - Do not use std::sort or STL algorithm substitutes in these tests.
 */


#include <iostream>
#include <cassert>
#include "../include/data_structures/SortingSearching.h"

using namespace std;

int main() {

    Book b1(105, "Python", "A", "Programming", 800, 10, 1, true);
    Book b2(102, "C++", "B", "Programming", 500, 5, 1, true);
    Book b3(104, "Java", "C", "Programming", 700, 8, 1, true);
    Book b4(101, "Algorithms", "D", "Education", 900, 4, 1, true);
    Book b5(103, "Data Structures", "E", "Education", 600, 6, 1, true);

    Book* books[5] = {&b1, &b2, &b3, &b4, &b5};

    cout << "===== SORTING TESTS =====" << endl;

    // Test 1: Sort by ID
    selectionSortById(books, 5);
    for (int i = 0; i < 5; i++)
        assert(books[i]->getBookId() == 101 + i);
    cout << "PASS: Sort by ID" << endl;

    // Test 2: Sort by Title
    selectionSortByTitle(books, 5);
    for (int i = 0; i < 4; i++)
        assert(books[i]->getTitle() <= books[i + 1]->getTitle());
    cout << "PASS: Sort by Title" << endl;

    // Test 3: Sort by Price
    selectionSortByPrice(books, 5);
    for (int i = 0; i < 4; i++)
        assert(books[i]->getPrice() <= books[i + 1]->getPrice());
    cout << "PASS: Sort by Price" << endl;

    // Test 4: One-element array
    Book* single[1] = {&b1};
    selectionSortById(single, 1);
    assert(single[0]->getBookId() == 105);
    cout << "PASS: One-element array" << endl;

    // Test 5: Empty array
    selectionSortById(nullptr, 0);
    cout << "PASS: Empty array" << endl;

    // Test 6: Reverse order
    Book* reverseArray[5] = {&b1, &b2, &b3, &b4, &b5};
    selectionSortById(reverseArray, 5);
    for (int i = 0; i < 5; i++)
        assert(reverseArray[i]->getBookId() == 101 + i);
    cout << "PASS: Reverse/random order sorting" << endl;

    cout << "\n===== SEARCHING TESTS =====" << endl;

    selectionSortById(books, 5);


    Book* descending[5] = {&b1, &b3, &b5, &b2, &b4};
    selectionSortById(descending, 5);

    for (int i = 0; i < 5; i++)
        assert(descending[i]->getBookId() == 101 + i);

    cout << "PASS: Reverse-ordered array" << endl;


    Book b6(106, "C++", "F", "Programming", 500, 3, 1, true);
    Book* equalTitles[2] = {&b2, &b6};

    selectionSortByTitle(equalTitles, 2);

    assert(equalTitles[0]->getTitle() == equalTitles[1]->getTitle());
    cout << "PASS: Equal titles" << endl;

   // Test: Already sorted array
Book* alreadySorted[5] = {&b4, &b2, &b5, &b3, &b1};

selectionSortById(alreadySorted, 5);

for (int i = 0; i < 5; i++)
    assert(alreadySorted[i]->getBookId() == 101 + i);

cout << "PASS: Already sorted array" << endl;
    // Test: Equal prices
Book* equalPrices[2] = {&b2, &b6};

selectionSortByPrice(equalPrices, 2);

assert(equalPrices[0]->getPrice() == equalPrices[1]->getPrice());
cout << "PASS: Equal prices" << endl;


    assert(linearSearch(books, 5, 103) == 2);
    cout << "PASS: Linear Search existing ID" << endl;


    assert(linearSearch(books, 5, 999) == -1);
    cout << "PASS: Linear Search missing ID" << endl;


    assert(binarySearch(books, 5, 104) == 3);
    cout << "PASS: Binary Search existing ID" << endl;


    assert(binarySearch(books, 5, 999) == -1);
    cout << "PASS: Binary Search missing ID" << endl;


    assert(linearSearch(nullptr, 0, 101) == -1);
    assert(binarySearch(nullptr, 0, 101) == -1);
    cout << "PASS: Empty array search" << endl;

    cout << "\n===== LINKED LIST TESTS =====" << endl;

    LinkedList<Book> list;
    list.insertAtEnd(b1);
    list.insertAtEnd(b2);
    list.insertAtEnd(b3);


    // Search LinkedList
    Book* found = linearSearch(list, 102);
    assert(found != nullptr);
    assert(found->getBookId() == 102);
    cout << "PASS: LinkedList search existing ID" << endl;

    assert(linearSearch(list, 999) == nullptr);
    cout << "PASS: LinkedList search missing ID" << endl;

    // Sorting a separate array must not change LinkedList order
    Book* temp[3] = {
        linearSearch(list, b1.getBookId()),
        linearSearch(list, b2.getBookId()),
        linearSearch(list, b3.getBookId())
    };
    const int originalOrder[] = {b1.getBookId(), b2.getBookId(), b3.getBookId()};

    selectionSortById(temp, 3);

    int index = 0;
    list.forEach([&](const Book& book) {
        assert(index < 3);
        assert(book.getBookId() == originalOrder[index]);
        ++index;
    });
    assert(index == 3);
    cout << "PASS: Original LinkedList order unchanged" << endl;

    cout << "\n===== ALL TESTS PASSED =====" << endl;

    return 0;
}
