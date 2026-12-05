/*
 * Phase: 2 - Data Structures
 *
 * Hash Table ADT
 * ==============
 *
 * Purpose:
 * - Secondary index for fast Book ID lookup.
 *
 * Implementation:
 * - Array of buckets using separate chaining.
 * - Collision chains must be manually implemented.
 *
 * State:
 * - HashNode: stores key (int id), non-owning value pointer (Book* or generic value),
 *   and next pointer for separate chaining.
 * - buckets: dynamically allocated array of HashNode* (size = capacity), initialized to nullptr.
 * - capacity: fixed prime number (recommended: 11) to minimize collisions without dynamic rehashing.
 * - size: number of stored entries.
 *
 * Operations:
 * - hashFunction(key): calculate a valid bucket index using: abs(key) % capacity.
 * - insert(key, value): insert a unique key and non-owning value pointer; reject duplicate IDs.
 * - search(key): return the matching value pointer, or nullptr if not found.
 * - remove(key): remove one matching entry from its collision chain and report success/failure.
 * - display(): display each bucket index and its collision chain.
 * - isEmpty(): return true when size == 0.
 *
 * Required behaviour:
 * - Collisions must remain in separate chains at the same bucket.
 * - Removing a key must not remove unrelated chain entries.
 * - Empty buckets and missing keys must be handled safely.
 * - Duplicate IDs must be rejected.
 *
 * Confirmed design decisions:
 * - Initial capacity: 11 (fixed prime).
 * - Exact hash formula: abs(key) % 11.
 * - Resizing: Fixed capacity; no dynamic rehashing required for project scope.
 *
 * Ownership:
 * - The table owns chain nodes, but not the Book records they reference.
 * - Removing or destroying table entries must not delete owned Book objects.
 *
 * STL restriction:
 * - Do not use std::unordered_map or std::vector for buckets or chains.
 */

#pragma once
#include <iostream>
#include "../entities/Book.h"

using namespace std;

// Node for separate chaining
class HashNode {
public:
    int key;
    Book* value;
    HashNode* next;

    HashNode(int key, Book* value, HashNode* next = nullptr)
        : key(key), value(value), next(next) {}
};

class HashTable {
private:
    HashNode** buckets;
    int capacity;
    int size;

public:
    // Constructor
    HashTable() : capacity(11), size(0) {
        buckets = new HashNode*[capacity];

        for (int i = 0; i < capacity; i++) {
            buckets[i] = nullptr;
        }
    }

    // Prevent shallow copying
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // Calculate bucket index
    int hashFunction(int key) const {
        long long positiveKey = key;

        if (positiveKey < 0) {
            positiveKey = -positiveKey;
        }

        return positiveKey % capacity;
    }

    // Insert a new entry
    bool insert(int key, Book* value) {
        if (value == nullptr) {
            return false;
        }

        int index = hashFunction(key);
        HashNode* current = buckets[index];

        // Reject duplicate keys
        while (current != nullptr) {
            if (current->key == key) {
                return false;
            }

            current = current->next;
        }

        // Insert at beginning of chain
        buckets[index] = new HashNode(key, value, buckets[index]);

        size++;
        return true;
    }

    // Search for a key
    Book* search(int key) const {
        int index = hashFunction(key);
        HashNode* current = buckets[index];

        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Remove an entry
    bool remove(int key) {
        int index = hashFunction(key);

        HashNode* current = buckets[index];
        HashNode* previous = nullptr;

        while (current != nullptr) {
            if (current->key == key) {

                // Removing first node
                if (previous == nullptr) {
                    buckets[index] = current->next;
                }
                else {
                    previous->next = current->next;
                }

                delete current;
                size--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Display all buckets and chains
    void display() const {
        for (int i = 0; i < capacity; i++) {
            cout << "Bucket " << i << ": ";

            HashNode* current = buckets[i];

            if (current == nullptr) {
                cout << "Empty";
            }

            while (current != nullptr) {
                cout << current->key;

                if (current->next != nullptr) {
                    cout << " -> ";
                }

                current = current->next;
            }

            cout << endl;
        }
    }

    // Check whether table is empty
    bool isEmpty() const {
        return size == 0;
    }

    // Return number of entries
    int getSize() const {
        return size;
    }

    // Delete all chain nodes
    void clear() {
        for (int i = 0; i < capacity; i++) {
            HashNode* current = buckets[i];

            while (current != nullptr) {
                HashNode* temp = current;
                current = current->next;

                delete temp;
            }

            buckets[i] = nullptr;
        }

        size = 0;
    }

    // Destructor
    ~HashTable() {
        clear();
        delete[] buckets;
    }
};
