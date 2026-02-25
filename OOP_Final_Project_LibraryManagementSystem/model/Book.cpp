#include "Book.h"
using namespace std;

Book::Book(const string& title, const string& author, const string& isbn, int year)
    : title(title), author(author), isbn(isbn), publicationYear(year) { }

string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getISBN() const { return isbn; }
int Book::getYear() const { return publicationYear; }

void Book::setTitle(const string& title) { this->title = title; }
void Book::setAuthor(const string& author) { this->author = author; }
void Book::setISBN(const string& isbn) { this->isbn = isbn; }
void Book::setYear(int year) { this->publicationYear = year; }

bool Book::operator==(const Book& other) const 
{
    return isbn == other.isbn;
}
