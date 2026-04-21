#pragma once

#include <cstddef>
#include <utility>

#include "container/dynamic_array.hpp"

template <typename T>
std::pair<std::size_t, std::size_t> partition(T* data, std::size_t left, std::size_t right) {
    const T pivot = data[right];

    std::size_t lt = left;
    std::size_t gt = right;
    std::size_t i  = left;

    while (i <= gt) {
        if (data[i] < pivot) {
            std::swap(data[i], data[lt]);
            ++lt;
            ++i;
        } else if (pivot < data[i]) {
            std::swap(data[i], data[gt]);
            --gt;
        } else {
            ++i;
        }
    }

    return {lt, gt};
}


template <typename T>
void quicksort(T* data, std::size_t left, std::size_t right) {
    if (left >= right) {
        return;
    }

    auto [lt, gt] = partition(data, left, right);

    if (lt > left) {
        quicksort(data, left, lt - 1);
    }

    if (gt < right) {
        quicksort(data, gt + 1, right);
    }
}


template <typename T>
void quicksort(DynamicArray<T>& array) {
    if (array.size() <= 1) {
        return;
    }

    quicksort(array.data(), 0, array.size() - 1);
}