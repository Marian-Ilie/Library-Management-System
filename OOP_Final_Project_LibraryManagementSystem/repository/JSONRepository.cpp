#include "JSONRepository.h"
#include "nlohmann/json/json.hpp"
#include <fstream>
#include <stdexcept>

using json = nlohmann::json;

JSONRepository::JSONRepository(const std::string& file) : filename(file) {
    loadFromFile();
}

void JSONRepository::add(const Book& book) {
    if (books.find(book.getISBN()) != books.end()) {
        throw std::runtime_error("Book with this ISBN already exists.");
    }
    books[book.getISBN()] = book;
    saveToFile();
}

void JSONRepository::remove(const std::string& isbn) {
    if (books.erase(isbn) == 0) {
        throw std::runtime_error("Book not found.");
    }
    saveToFile();
}

void JSONRepository::update(const Book& book) {
    if (books.find(book.getISBN()) == books.end()) {
        throw std::runtime_error("Book not found.");
    }
    books[book.getISBN()] = book;
    saveToFile();
}

Book JSONRepository::getByISBN(const std::string& isbn) const {
    auto it = books.find(isbn);
    if (it == books.end()) {
        throw std::runtime_error("Book not found.");
    }
    return it->second;
}

std::vector<Book> JSONRepository::getAll() const {
    std::vector<Book> all;
    for (const auto& [_, book] : books) {
        all.push_back(book);
    }
    return all;
}

void JSONRepository::loadFromFile() {
    std::ifstream in(filename);
    if (!in.is_open()) return;

    json j;
    in >> j;
    books.clear();

    for (const auto& elem : j) {
        Book b(
            elem.at("title").get<std::string>(),
            elem.at("author").get<std::string>(),
            elem.at("isbn").get<std::string>(),
            elem.at("year").get<int>()
        );
        books[b.getISBN()] = b;
    }
}

void JSONRepository::saveToFile() const {
    json j = json::array();
    for (const auto& [_, book] : books) {
        j.push_back({
            {"title", book.getTitle()},
            {"author", book.getAuthor()},
            {"isbn", book.getISBN()},
            {"year", book.getYear()}
            });
    }
    std::ofstream out(filename);
    out << j.dump(4);
}
