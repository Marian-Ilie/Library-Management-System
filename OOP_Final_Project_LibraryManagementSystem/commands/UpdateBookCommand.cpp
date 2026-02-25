#include "UpdateBookCommand.h"

UpdateBookCommand::UpdateBookCommand(std::shared_ptr<Repository> r, const Book& oldB, const Book& newB)
    : repo(r), oldBook(oldB), newBook(newB) {
}

void UpdateBookCommand::execute() {
    repo->update(newBook);
}

void UpdateBookCommand::undo() {
    repo->update(oldBook);
}
