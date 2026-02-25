#pragma once
#include <string>
using namespace std;

class Book
{
private:
	string title;
	string author;
	string isbn;
	int publicationYear;

public:
	Book(const string& title, const string& author, const string& isbn, int year);
	Book() = default;
	string getTitle() const;
	string getAuthor() const;
	string getISBN() const;
	int getYear() const;

	void setTitle(const string& title);
	void setAuthor(const string& author);
	void setISBN(const string& isbn);
	void setYear(int year);

	bool operator==(const Book& other) const;
};
