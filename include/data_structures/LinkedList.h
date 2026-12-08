/*
 * Phase: 2 - Data Structures
 *
 * Linked List ADT
 * ===============
 *
 * Purpose:
 * - Own values of any copyable type.
 *
 * Implementation:
 * - Singly linked list.
 *
 * State:
 * - Node: stores a value of type T and a pointer to the next node.
 * - head: pointer to the first node; nullptr when the list is empty.
 * - tail: pointer to the last node; nullptr when the list is empty.
 * - size: number of nodes currently in the list.
 *
 * Operations:
 * - insertAtBeginning(value): insert a node at the head.
 * - insertAtEnd(value): insert a node after the last node.
 * - eraseIf(matches): remove the first matching element; return success/failure.
 * - findIf(matches): return a pointer to the first matching element, or nullptr.
 * - forEach(visit): pass each element to visit as a const reference.
 * - isEmpty(): return true when the list contains no nodes.
 * - getSize(): return the number of nodes.
 *
 * Required behaviour:
 * - Insertion into an empty list must set head.
 * - End insertion must place the node after the final node.
 * - Deleting the head must advance head.
 * - Deleting a missing key must leave the list unchanged.
 * - Searching for a missing key must return nullptr.
 * - The destructor must release every allocated node.
 *
 * Ownership:
 * - The Linked List owns dynamically allocated nodes.
 * - Pointers to stored values stay valid until their nodes are removed.
 *
 * STL restriction:
 * - Do not use std::list, std::vector, or another STL container for the nodes.
 */

#pragma once

template <typename T>
class LinkedList {
private:
    class Node {
    public:
        T value;
        Node* next;

        Node(const T& value) : value(value), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int size;

public:
    LinkedList(): head(nullptr), tail(nullptr), size(0) {};

    // Disable copy constructor
    LinkedList(const LinkedList&) = delete;
    // Disable assignment consturctor
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() {
        clear();
    }

    template <typename Predicate>
    T* findIf(Predicate matches) {
        Node* current = head;
        while (current != nullptr) {
            if (matches(current->value)) {
                return &current->value;
            }
            current = current->next;
        }
        return nullptr;
    }

    template <typename Predicate>
    const T* findIf(Predicate matches) const {
        const Node* current = head;
        while (current != nullptr) {
            if (matches(current->value)) {
                return &current->value;
            }
            current = current->next;
        }
        return nullptr;
    }

    void insertAtBeginning(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;

        if (tail == nullptr) {
            tail = newNode;
        }

        size++;
    }

    void insertAtEnd(const T& value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        size++;
    }

    template <typename Predicate>
    bool eraseIf(Predicate matches) {
        Node* previous = nullptr;
        Node* current = head;

        while (current != nullptr) {
            if (matches(current->value)) {
                if (previous == nullptr) {
                    head = current->next;
                } else {
                    previous->next = current->next;
                }

                if (current == tail) {
                    tail = previous;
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

    template <typename Visitor>
    void forEach(Visitor visit) const {
        for (const Node* current = head; current != nullptr; current = current->next) {
            visit(current->value);
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int getSize() const {
        return size;
    }

    void clear() {
        while (head != nullptr) {
            Node* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
        }

        tail = nullptr;
        size = 0;
    }
};
