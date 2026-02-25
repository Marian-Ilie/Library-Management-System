#include "controller/LibraryController.h"
#include "repository/CSVRepository.h"
#include "model/Book.h"
#include <cassert>
#include <iostream>

void testControllerOperations() {
    auto repo = std::make_shared<CSVRepository>("test_books.csv");
    LibraryController controller(repo);

    Book book("Dune", "Frank Herbert", "123999", 1965);
    controller.addBook(book);
    assert(controller.getAllBooks().size() == 1);
    assert(controller.getAllBooks()[0].getTitle() == "Dune");

    controller.removeBook("Dune");
    assert(controller.getAllBooks().empty());

    std::cout << "Controller operations test passed.\n";
}

