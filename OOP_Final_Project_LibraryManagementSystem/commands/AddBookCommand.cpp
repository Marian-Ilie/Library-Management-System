#include "AddBookCommand.h"

AddBookCommand::AddBookCommand(shared_ptr<Repository> repo, const Book& book)
    : repo(repo), book(book) {
}

void AddBookCommand::execute() {
    repo->add(book);
}

void AddBookCommand::undo() {
    repo->remove(book.getISBN());
}
