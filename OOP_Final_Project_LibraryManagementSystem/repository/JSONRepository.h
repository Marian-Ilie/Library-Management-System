#pragma once
#include "repository/Repository.h"
#include <string>
#include <unordered_map>

class JSONRepository : public Repository {
private:
    std::string filename;
    std::unordered_map<std::string, Book> books;

public:
    explicit JSONRepository(const std::string& file);
    void add(const Book& book) override;
    void remove(const std::string& isbn) override;
    void update(const Book& book) override;

    Book getByISBN(const std::string& isbn) const override;
    std::vector<Book> getAll() const override;

    void loadFromFile() override;
    void saveToFile() const override;
};
