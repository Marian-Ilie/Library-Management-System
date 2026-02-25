#include "CSVRepository.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
using namespace std;

CSVRepository::CSVRepository(const string& file) : filename(file) {
    loadFromFile();
}

void CSVRepository::add(const Book& book) {
    for (const auto& b : books) {
        if (b.getISBN() == book.getISBN())
            throw runtime_error("Book already exists.");
    }
    books.push_back(book);
    saveToFile();
}

void CSVRepository::remove(const string& isbn) {
    auto it = remove_if(books.begin(), books.end(), [&](const Book& b) {
        return b.getISBN() == isbn;
        });

    if (it == books.end())
        throw runtime_error("Book not found.");

    books.erase(it, books.end());
    saveToFile();
}

void CSVRepository::update(const Book& book) {
    for (auto& b : books) {
        if (b.getISBN() == book.getISBN()) {
            b = book;
            saveToFile();
            return;
        }
    }
    throw runtime_error("Book not found.");
}

Book CSVRepository::getByISBN(const string& isbn) const {
    for (const auto& b : books) {
        if (b.getISBN() == isbn)
            return b;
    }
    throw runtime_error("Book not found.");
}

vector<Book> CSVRepository::getAll() const {
    return books;
}

void CSVRepository::loadFromFile() {
    books.clear();
    ifstream fin(filename);
    string line;

    while (getline(fin, line)) {
        if (line.empty()) continue; 

        istringstream ss(line);
        string title, author, isbn, yearStr;

        if (!getline(ss, title, ',') || !getline(ss, author, ',') ||
            !getline(ss, isbn, ',') || !getline(ss, yearStr, ',')) {
            cerr << "Malformed line skipped: " << line << endl;
            continue;
        }

        try {
            int year = stoi(yearStr);
            books.emplace_back(title, author, isbn, year);
        }
        catch (const std::exception& e) {
            cerr << "Error parsing line: " << line << " (" << e.what() << ")" << endl;
        }
    }
}


void CSVRepository::saveToFile() const {
    ofstream fout(filename);
    for (const auto& b : books) {
        fout << b.getTitle() << "," << b.getAuthor() << "," << b.getISBN() << "," << b.getYear() << "\n";
    }
}
