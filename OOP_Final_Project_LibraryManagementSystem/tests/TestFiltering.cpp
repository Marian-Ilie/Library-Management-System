#include "filters/FilterByAuthor.h"
#include "model/Book.h"
#include <vector>
#include <cassert>
#include <iostream>

void testAuthorFilter() {
    std::vector<Book> books = {
        Book("Book1", "AuthorA","199743", 2000),
        Book("Book2", "AuthorB","188652", 2001),
        Book("Book3", "AuthorA","299763", 2002)
    };
    FilterByAuthor filter("AuthorA");
    auto result = filter.apply(books);
    assert(result.size() == 2);
    std::cout << "AuthorFilter test passed.\n";
}

