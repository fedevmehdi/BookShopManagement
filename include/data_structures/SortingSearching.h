/*
 * Phase: 2 - Data Structures
 *
 * Sorting and Searching Utility ADT
 * =================================
 *
 * Purpose:
 * - Provide manually implemented sorting and searching algorithms.
 *
 * Scope:
 * - Sort temporary arrays of Book pointers.
 * - Never alter the primary Linked List order merely for display.
 *
 * Selection Sort operations:
 * - selectionSortById(array, size): sort ascending by Book ID (prerequisite for binarySearch).
 * - selectionSortByTitle(array, size): sort ascending by title.
 * - selectionSortByPrice(array, size): sort ascending by price.
 *
 * Selection Sort requirements:
 * - Manual implementation.
 * - Handle empty and one-element arrays.
 * - Handle already sorted and reverse-ordered arrays.
 * - Swap equal values only as required; define tie behaviour consistently.
 *
 * Searching operations:
 * - linearSearch(collectionOrArray, key): sequential search.
 * - binarySearch(sortedArray, size, key): search sorted data.
 *
 * Searching requirements:
 * - Linear Search works on sorted or unsorted data.
 * - Binary Search requires data sorted by the same key.
 * - Binary Search may use a temporary array sorted by Book ID.
 * - Missing array indices should return -1.
 * - Pointer-based searches should return nullptr when no match exists.
 *
 * Restrictions:
 * - Do not perform Binary Search directly on a Linked List.
 * - Do not use std::sort or other STL sorting/algorithm substitutes.
 */

#pragma once

#include "../entities/Book.h"
#include "LinkedList.h"

// Selection Sort by Book ID
inline void selectionSortById(Book* array[], int size) {
    if (array == nullptr || size <= 1) return;

    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < size; j++) {
            if (array[j]->getBookId() < array[minIndex]->getBookId()) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            Book* temp = array[i];
            array[i] = array[minIndex];
            array[minIndex] = temp;
        }
    }
}

// Selection Sort by Title
template <typename BookType>
inline void selectionSortByTitle(BookType* array[], int size) {
    if (array == nullptr || size <= 1) return;

    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < size; j++) {
            if (array[j]->getTitle() < array[minIndex]->getTitle()) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            BookType* temp = array[i];
            array[i] = array[minIndex];
            array[minIndex] = temp;
        }
    }
}

inline void selectionSortByTitle(Book* array[], int size) {
    selectionSortByTitle<Book>(array, size);
}

// Selection Sort by Price
template <typename BookType>
inline void selectionSortByPrice(BookType* array[], int size) {
    if (array == nullptr || size <= 1) return;

    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < size; j++) {
            if (array[j]->getPrice() < array[minIndex]->getPrice()) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            BookType* temp = array[i];
            array[i] = array[minIndex];
            array[minIndex] = temp;
        }
    }
}

inline void selectionSortByPrice(Book* array[], int size) {
    selectionSortByPrice<Book>(array, size);
}

// Linear Search in Book pointer array by ID
inline int linearSearch(Book* array[], int size, int key) {
    if (array == nullptr || size <= 0) return -1;

    for (int i = 0; i < size; i++) {
        if (array[i] != nullptr && array[i]->getBookId() == key) {
            return i;
        }
    }

    return -1;
}

// Linear Search in LinkedList by ID
inline Book* linearSearch(LinkedList<Book>& list, int key) {
    return list.findIf([key](const Book& book) {
        return book.getBookId() == key;
    });
}

// Binary Search in array sorted by Book ID
inline int binarySearch(Book* array[], int size, int key) {
    if (array == nullptr || size <= 0) return -1;

    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (array[mid] == nullptr) return -1;

        int currentId = array[mid]->getBookId();

        if (currentId == key) {
            return mid;
        }
        else if (currentId < key) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return -1;
}
