#pragma once

#include <cmath>
#include <cstddef>
#include <memory>
#include <utility>

#include "container/dynamic_array.hpp"
#include "model/record.hpp"
#include "sort/insertion_sort.hpp"

inline std::size_t bucket_index(double rating, std::size_t n) {
    if (n <= 1) {
        return 0;
    }

    double t = rating / 10.0;

    if (t <= 0.0) {
        return 0;
    }

    if (t >= 1.0) {
        return n - 1;
    }

    return static_cast<std::size_t>(std::floor(static_cast<double>(n) * t));
}

inline void bucket_sort(DynamicArray<Record>& array) {
    if (array.size() <= 1) {
        return;
    }

    const std::size_t n = array.size();

    auto buckets = std::make_unique<DynamicArray<Record>[]>(n);

    for (std::size_t i = 0; i < n; ++i) {
        const std::size_t b = bucket_index(array[i].rating, n);
        buckets[b].push_back(array[i]);
    }

    for (std::size_t b = 0; b < n; ++b) {
        insertion_sort(buckets[b]);
    }

    DynamicArray<Record> sorted;

    for (std::size_t b = 0; b < n; ++b) {
        const DynamicArray<Record>& bucket = buckets[b];
        for (std::size_t i = 0; i < bucket.size(); ++i) {
            sorted.push_back(bucket[i]);
        }
    }

    for (std::size_t i = 0; i < n; ++i) {
        array[i] = std::move(sorted[i]);
    }
}