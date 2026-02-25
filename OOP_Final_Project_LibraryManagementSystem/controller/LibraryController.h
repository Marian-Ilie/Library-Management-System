#pragma once

#include "model/Book.h"
#include "repository/Repository.h"
#include "commands/Command.h"
#include <memory>
#include <vector>
#include <stack>

using namespace std;

class LibraryController {
private:
    shared_ptr<Repository> repo;
    stack<shared_ptr<Command>> undoStack;
    stack<shared_ptr<Command>> redoStack;

public:
    LibraryController(shared_ptr<Repository> repository);

    void addBook(const Book& book);
    void removeBook(const string& isbn);
    void updateBook(const Book& book);

    void undo();
    void redo();

    Book getBookByISBN(const string& isbn) const;
    vector<Book> getAllBooks() const;

    vector<Book> filterByAuthor(const string& author) const;
};
