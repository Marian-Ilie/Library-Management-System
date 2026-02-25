#include "LibraryController.h"
#include "commands/AddBookCommand.h"
#include "commands/RemoveBookCommand.h"
#include "commands/UpdateBookCommand.h"
#include <stdexcept>

LibraryController::LibraryController(shared_ptr<Repository> repository)
    : repo(repository) {
}

void LibraryController::addBook(const Book& book) {
    auto cmd = make_shared<AddBookCommand>(repo, book);
    cmd->execute();
    undoStack.push(cmd);
    while (!redoStack.empty()) redoStack.pop();
}

void LibraryController::removeBook(const string& isbn) {
    Book toRemove = repo->getByISBN(isbn);
    auto cmd = make_shared<RemoveBookCommand>(repo, toRemove);
    cmd->execute();
    undoStack.push(cmd);
    while (!redoStack.empty()) redoStack.pop();
}

void LibraryController::updateBook(const Book& book) {
    Book oldBook = repo->getByISBN(book.getISBN());
    auto cmd = make_shared<UpdateBookCommand>(repo, oldBook, book);
    cmd->execute();
    undoStack.push(cmd);
    while (!redoStack.empty()) redoStack.pop();
}

void LibraryController::undo() {
    if (!undoStack.empty()) {
        auto cmd = undoStack.top();
        cmd->undo();
        undoStack.pop();
        redoStack.push(cmd);
    }
}

void LibraryController::redo() {
    if (!redoStack.empty()) {
        auto cmd = redoStack.top();
        cmd->execute();
        redoStack.pop();
        undoStack.push(cmd);
    }
}

Book LibraryController::getBookByISBN(const string& isbn) const {
    return repo->getByISBN(isbn);
}

vector<Book> LibraryController::getAllBooks() const {
    return repo->getAll();
}

vector<Book> LibraryController::filterByAuthor(const string& author) const {
    vector<Book> filtered;
    for (const auto& book : repo->getAll()) {
        if (book.getAuthor() == author)
            filtered.push_back(book);
    }
    return filtered;
}
