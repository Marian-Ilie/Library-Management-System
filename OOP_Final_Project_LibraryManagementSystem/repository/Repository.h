#pragma once
#include "model/Book.h"
#include <vector>
#include <memory>

using namespace std;

class Repository {
public:
    virtual void add(const Book& book) = 0;
    virtual void remove(const string& isbn) = 0;
    virtual void update(const Book& book) = 0;

    virtual Book getByISBN(const string& isbn) const = 0;
    virtual vector<Book> getAll() const = 0;

    virtual void loadFromFile() = 0;
    virtual void saveToFile() const = 0;

    virtual ~Repository() = default;
};