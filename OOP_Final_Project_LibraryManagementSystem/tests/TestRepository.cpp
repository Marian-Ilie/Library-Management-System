#include "repository/CSVRepository.h"
#include "repository/JSONRepository.h"
#include "model/Book.h"
#include <cassert>
#include <iostream>

void testCSVRepository() {
    CSVRepository repo("test_books.csv");
    Book b1("1984", "George Orwell","997630", 1949);
    repo.add(b1);
    assert(repo.getAll().size() == 1);
    assert(repo.getAll()[0].getTitle() == "1984");
    repo.remove("1984");
    assert(repo.getAll().empty());
    std::cout << "CSV Repository tests passed.\n";
}

void testJSONRepository() {
    JSONRepository repo("test_books.json");
    Book b1("Brave New World", "Aldous Huxley","877790", 1932);
    repo.add(b1);
    assert(repo.getAll().size() == 1);
    assert(repo.getAll()[0].getAuthor() == "Aldous Huxley");
    repo.remove("Brave New World");
    assert(repo.getAll().empty());
    std::cout << "JSON Repository tests passed.\n";
}
