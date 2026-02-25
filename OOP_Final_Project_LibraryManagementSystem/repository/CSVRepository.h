#pragma once
#include "Repository.h"
#include <fstream>
using namespace std;

class CSVRepository : public Repository {
private:
    string filename;
    vector<Book> books;

public:
    CSVRepository(const string& file);

    void add(const Book& book) override;
    void remove(const string& isbn) override;
    void update(const Book& book) override;

    Book getByISBN(const string& isbn) const override;
    vector<Book> getAll() const override;

    void loadFromFile() override;
    void saveToFile() const override;
};
