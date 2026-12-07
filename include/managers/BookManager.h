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
#include "SupplierManager.h"
using namespace std;

class BookManager {
private:
    LinkedList<Book> books;
    BST<Book> bst;
    HashTable htable;
    SupplierManager* suppliers = nullptr;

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

public:
    BookManager(){};
    void add(Book book) {
        if(book.isValid() && bst.search(book.getBookId()) == nullptr) {
            books.insertAtEnd(book);
            Book* storedBook = linearSearch(books, book.getBookId());
            bst.insert(book.getBookId(), storedBook);
            htable.insert(book.getBookId(), storedBook);
            return;
        } else {
            cout << "Failed to validate book format" << endl;
        }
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
        Book* existing = linearSearch(books, id);
        if (existing == nullptr || !updated.isValid()) {
            return false;
        }
        if(updated.getBookId() != id) {
            return false;
        }

        *existing = updated;
        return true;
    }

    void remove(int id) {
        if(bst.search(id) != nullptr) {
            htable.remove(id);
            bst.deleteNode(id);
            books.eraseIf([id](const Book& book) {
                return book.getBookId() == id;
            });
        } else {
            cout << "ID does not exists!" << endl;
        }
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
