
#include "../include/data_structures/SortingSearching.h"

// Selection Sort by Book ID
void selectionSortById(Book* array[], int size) {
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
void selectionSortByTitle(Book* array[], int size) {
    if (array == nullptr || size <= 1) return;

    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < size; j++) {
            if (array[j]->getTitle() < array[minIndex]->getTitle()) {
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

// Selection Sort by Price
void selectionSortByPrice(Book* array[], int size) {
    if (array == nullptr || size <= 1) return;

    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < size; j++) {
            if (array[j]->getPrice() < array[minIndex]->getPrice()) {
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

// Linear Search in Book pointer array by ID
int linearSearch(Book* array[], int size, int key) {
    if (array == nullptr || size <= 0) return -1;

    for (int i = 0; i < size; i++) {
        if (array[i] != nullptr && array[i]->getBookId() == key) {
            return i;
        }
    }

    return -1;
}

// Linear Search in LinkedList by ID
Book* linearSearch(LinkedList& list, int key) {
    BookNode* current = list.head;

    while (current != nullptr) {
        if (current->book.getBookId() == key) {
            return &current->book;
        }

        current = current->next;
    }

    return nullptr;
}

// Binary Search in array sorted by Book ID
int binarySearch(Book* array[], int size, int key) {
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
