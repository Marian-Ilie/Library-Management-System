#include "controller/LibraryController.h"
#include "repository/CSVRepository.h"
#include "model/Book.h"
#include <cassert>
#include <iostream>

void testUndoRedo() {
    auto repo = std::make_shared<CSVRepository>("test_books.csv");
    LibraryController controller(repo);

    Book book("Sapiens", "Yuval Noah Harari","199333", 2011);
    controller.addBook(book);
    assert(controller.getAllBooks().size() == 1);

    controller.undo();
    assert(controller.getAllBooks().empty());

    controller.redo();
    assert(controller.getAllBooks().size() == 1);
    std::cout << "Undo/Redo test passed.\n";
}

