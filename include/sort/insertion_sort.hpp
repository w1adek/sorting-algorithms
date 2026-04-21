#pragma once

#include <cstddef>
#include <utility>

#include "container/dynamic_array.hpp"

template <typename T>
void insertion_sort(T* data, std::size_t left, std::size_t right) {
    if (left >= right) {
        return;
    }

    for (std::size_t i = left + 1; i <= right; ++i) {
        T key = std::move(data[i]);
        std::size_t j = i;
        while (j > left && key < data[j - 1]) {
            data[j] = std::move(data[j - 1]);
            --j;
        }

        data[j] = std::move(key);
    }
}

template <typename T>
void insertion_sort(DynamicArray<T>& array) {
    if (array.size() <= 1) {
        return;
    }

    insertion_sort(array.data(), 0, array.size() - 1);
}