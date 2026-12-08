/*
 * Phase: 4 - Book Management
 *
 * Book Manager Contract
 * Responsibilities:
 * - Add, update, delete, search, and display books.
 * - Keep the primary Linked List and secondary BST/Hash Table consistent.
 * - Validate stock and references before changing records.
 * - Produce sorted temporary Book-pointer arrays for display.
 *
 * Required behavior:
 * - Add: insert once into list and both indexes.
 * - Update: preserve index IDs and keep indexes synchronized.
 * - Delete: remove from indexes and release the owned Book record safely.
 * - Search: support ID lookup and ID/title/other agreed keys.
 */
#pragma once
#include <iostream>
#include <memory>
#include <string>
#include "../entities/Book.h"
#include "../data_structures/LinkedList.h"
#include "../data_structures/BST.h"
#include "../data_structures/HashTable.h"
#include "../data_structures/SortingSearching.h"
#include "OrderManager.h"
#include "SupplierManager.h"
using namespace std;

class BookManager {
private:
    LinkedList<Book> books;
    BST<Book> bst;
    HashTable htable;
    const SupplierManager& suppliers;
    const OrderManager& orders;

public:
    BookManager(const SupplierManager& suppliers, const OrderManager& orders)
        : suppliers(suppliers), orders(orders) {}
    
    void displaySorted(void (*sortBooks)(const Book*[], int)) const {
        const int count = books.getSize();
        if (count == 0) {
            display();
            return;
        }

        std::unique_ptr<const Book*[]> sortedBooks(new const Book*[count]);
        int index = 0;
        books.forEach([&sortedBooks, &index](const Book& book) {
            sortedBooks[index] = &book;
            ++index;
        });
        

        sortBooks(sortedBooks.get(), count);
        for (int i = 0; i < count; ++i) {
            sortedBooks[i]->display();
            std::cout << '\n';
        }
    }

    void add(Book book) {
        const int id = book.getBookId();
        if (!book.isValid() || searchByID(id) != nullptr ||
            suppliers.searchSupplier(book.getSupplierId()) == nullptr) {
            cout << "Failed to validate book format" << endl;
            return;
        }

        books.insertAtEnd(book);
        Book* storedBook = linearSearch(books, id);
        const auto matchesId = [id](const Book& stored) { return stored.getBookId() == id; };
        try {
            if (htable.insert(id, storedBook)) {
                bst.insert(id, storedBook);
                return;
            }
        } catch (...) {
            htable.remove(id);
            books.eraseIf(matchesId);
            throw;
        }
        books.eraseIf(matchesId);
    }
    
    Book* searchByID(int id) {
        auto node = bst.search(id);
        if(node==nullptr) {
            return nullptr;
        }
        return node->book;
    }

    Book* searchByTitle(const std::string& title) {
        return books.findIf([&title](const Book& book) {
            return book.getTitle() == title;
        });
    }

    bool update(int id, Book updated) {
        Book* existing = searchByID(id);
        if (existing == nullptr || updated.getBookId() != id || !updated.isValid() ||
            suppliers.searchSupplier(updated.getSupplierId()) == nullptr) {
            return false;
        }

        *existing = updated;
        return true;
    }

    void remove(int id) {
        if (searchByID(id) == nullptr) {
            cout << "ID does not exists!" << endl;
            return;
        }
        if (orders.hasPendingOrderForBook(id)) {
            cout << "Cannot delete a book with pending orders." << endl;
            return;
        }

        htable.remove(id);
        bst.deleteNode(id);
        books.eraseIf([id](const Book& book) { return book.getBookId() == id; });
    }

    const LinkedList<Book>& getBooks() const {
        return books;
    }
    
    void display() const {
        if (books.isEmpty()) {
            std::cout << "The list is empty." << std::endl;
            return;
        }

        books.forEach([](const Book& book) {
            book.display();
            std::cout << std::endl;
        });
    }

    void displaySortedByTitle() const {
        displaySorted(selectionSortByTitle<const Book>);
    }

    void displaySortedByPrice() const {
        displaySorted(selectionSortByPrice<const Book>);
    }
};
