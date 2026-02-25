#pragma once
#include "commands/Command.h"
#include "repository/Repository.h"
#include "model/Book.h"
#include <memory>

class UpdateBookCommand : public Command {
private:
    std::shared_ptr<Repository> repo;
    Book oldBook;
    Book newBook;

public:
    UpdateBookCommand(std::shared_ptr<Repository> r, const Book& oldB, const Book& newB);
    void execute() override;
    void undo() override;
};
