#pragma once
#include "commands/Command.h"
#include "repository/Repository.h"
#include "model/Book.h"
#include <memory>

class RemoveBookCommand : public Command {
private:
    std::shared_ptr<Repository> repo;
    Book book;

public:
    RemoveBookCommand(std::shared_ptr<Repository> r, const Book& b);
    void execute() override;
    void undo() override;
};
