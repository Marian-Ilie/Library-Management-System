#include "RemoveBookCommand.h"

RemoveBookCommand::RemoveBookCommand(std::shared_ptr<Repository> r, const Book& b) : repo(r), book(b) {}

void RemoveBookCommand::execute() {
    repo->remove(book.getISBN());
}

void RemoveBookCommand::undo() {
    repo->add(book);
}
