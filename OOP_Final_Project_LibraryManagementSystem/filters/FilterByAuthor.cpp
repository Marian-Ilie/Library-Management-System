#include "FilterByAuthor.h"

FilterByAuthor::FilterByAuthor(const std::string& author) : author(author) {}

std::vector<Book> FilterByAuthor::apply(const std::vector<Book>& books) const {
    std::vector<Book> result;
    for (const auto& book : books) {
        if (book.getAuthor() == author)
            result.push_back(book);
    }
    return result;
}
