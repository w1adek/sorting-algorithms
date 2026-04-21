#include <iostream>
#include <string>
#include <chrono>
#include <cstddef>

#include "container/dynamic_array.hpp"
#include "model/record.hpp"
#include "io/csv_loader.hpp"
#include "sort/insertion_sort.hpp"
#include "sort/merge_sort.hpp"
#include "sort/quicksort.hpp"
#include "sort/bucket_sort.hpp"

struct SortResult {
    double time_ms;
    double avg;
    double med;
    bool sorted_ok;
};

bool parse_csv_line(const std::string& line, Record& out);

DynamicArray<Record> load_csv(const std::string& filename, std::size_t max_records);

DynamicArray<Record> copy_array(const DynamicArray<Record>& src) {
    DynamicArray<Record> dst;
    for (std::size_t i = 0; i < src.size(); ++i) {
        dst.push_back(src[i]);
    }

    return dst;
}

bool is_sorted(const DynamicArray<Record>& arr) {
    for (std::size_t i = 1; i < arr.size(); ++i) {
        if (arr[i].rating < arr[i - 1].rating) {
            return false;
        }
    }

    return true;
}

double average_rating(const DynamicArray<Record>& arr) {
    if (arr.size() == 0) {
        return 0.0;
    }

    double sum = 0.0;

    for (std::size_t i = 0; i < arr.size(); ++i) {
        sum += arr[i].rating;
    }

    return sum / static_cast<double>(arr.size());
}

double median_rating(const DynamicArray<Record>& arr) {
    if (arr.size() == 0) {
        return 0.0;
    }

    std::size_t n = arr.size();

    if (n % 2 == 1) {
        return arr[n / 2].rating;
    } else {
        return (arr[n / 2 - 1].rating + arr[n / 2].rating) / 2.0;
    }
}

SortResult test_insertion_sort(const DynamicArray<Record>& original) {
    auto arr = copy_array(original);

    auto start = std::chrono::high_resolution_clock::now();
    insertion_sort(arr);
    auto end = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    return {ms, average_rating(arr), median_rating(arr), is_sorted(arr)};
}

SortResult test_merge_sort(const DynamicArray<Record>& original) {
    auto arr = copy_array(original);

    auto start = std::chrono::high_resolution_clock::now();
    merge_sort(arr);
    auto end = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    return {ms, average_rating(arr), median_rating(arr), is_sorted(arr)};
}

SortResult test_quicksort(const DynamicArray<Record>& original) {
    auto arr = copy_array(original);

    auto start = std::chrono::high_resolution_clock::now();
    quicksort(arr);
    auto end = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    return {ms, average_rating(arr), median_rating(arr), is_sorted(arr)};
}

SortResult test_bucket_sort(const DynamicArray<Record>& original) {
    auto arr = copy_array(original);

    auto start = std::chrono::high_resolution_clock::now();
    bucket_sort(arr);
    auto end = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    return {ms, average_rating(arr), median_rating(arr), is_sorted(arr)};
}

void print_result(const std::string& name, const SortResult& r) {
    std::cout << name << ":\n";
    std::cout << "Czas: " << r.time_ms << " ms\n";
    std::cout << "Srednia: " << r.avg << "\n";
    std::cout << "Mediana: " << r.med << "\n";
    std::cout << "Poprawnosc: " << (r.sorted_ok ? "OK" : "BLAD!") << "\n";
}

int main() {
    const std::string path = "data/data.csv";

    const std::size_t sizes[] = {10000, 100000, 500000, 1000000, 0};
    const std::string labels[] = {"10 000", "100 000", "500 000", "1 000 000", "MAX"};
    const int num_sizes = 5;

    for (int s = 0; s < num_sizes; ++s) {
        std::cout << "Zestaw: " << labels[s] << " rekordow\n";

        auto data = load_csv(path, sizes[s]);
        std::cout << "Rozmiar tablicy: " << data.size() << "\n\n";

        //print_result("Insertion Sort", test_insertion_sort(data));
        //print_result("Merge Sort", test_merge_sort(data));
        print_result("Quicksort", test_quicksort(data));
        //print_result("Bucket Sort", test_bucket_sort(data));

        std::cout << "\n";
    }

    return 0;
}