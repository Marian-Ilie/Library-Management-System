#pragma once
#include "model/Book.h"
#include <vector>
#include <string>

class Filter {
public:
    virtual std::vector<Book> apply(const std::vector<Book>& books) const = 0;
    virtual ~Filter() = default;
};
