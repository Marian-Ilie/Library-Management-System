#pragma once

#include "Command.h"
#include "model/Book.h"
#include "repository/Repository.h"
#include <memory>

using namespace std;

class AddBookCommand : public Command {
private:
    shared_ptr<Repository> repo;
    Book book;

public:
    AddBookCommand(shared_ptr<Repository> repo, const Book& book);

    void execute() override;
    void undo() override;
};
