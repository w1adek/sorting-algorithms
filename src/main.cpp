#include <iostream>
#include <cstddef>

#include "container/dynamic_array.hpp"
#include "model/record.hpp"
#include "sort/merge_sort.hpp"


void print_records(const DynamicArray<Record>& records) {
    for (std::size_t i = 0; i < records.size(); ++i) {
        std::cout << "[" << records[i].rating << ": " << records[i].title << "]";
    }
    std::cout << std::endl;
}

int main() {
    DynamicArray<Record> records;

    records.push_back({"A", 7.2});
    records.push_back({"B", 9.1});
    records.push_back({"C", 6.5});
    records.push_back({"D", 7.2});
    records.push_back({"E", 6.5});

    auto by_rating = [](const Record& a, const Record& b) {
        return a.rating < b.rating;
    };
    
    std::cout << "Before sorting:" << std::endl;
    print_records(records);

    merge_sort(records, by_rating);

    std::cout << "After sorting:" << std::endl;
    print_records(records);

    return 0;
}