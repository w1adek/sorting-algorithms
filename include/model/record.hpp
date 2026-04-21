#pragma once

#include <string>

struct Record {
    std::string title;
    double rating = 0.0;

    bool operator<(const Record& other) const {
        return rating < other.rating;
    }
};