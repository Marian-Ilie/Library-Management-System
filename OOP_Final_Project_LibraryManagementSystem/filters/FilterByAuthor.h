#pragma once
#include "filters/Filter.h"

class FilterByAuthor : public Filter {
private:
    std::string author;

public:
    FilterByAuthor(const std::string& author);
    std::vector<Book> apply(const std::vector<Book>& books) const override;
};
