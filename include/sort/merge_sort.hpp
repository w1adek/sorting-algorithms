#pragma once

#include <cstddef>
#include <memory>

#include "container/dynamic_array.hpp"

template <typename T, typename Compare>
void merge_sort(DynamicArray<T>& array, Compare comp) {
    if (array.size() <= 1) {
        return;
    }

    auto buffer = std::make_unique<T[]>(array.size());
    merge_sort(array.data(), buffer.get(), 0, array.size() - 1, comp);
}

template <typename T, typename Compare>
void merge_sort(T* data, T* buffer, std::size_t left, std::size_t right, Compare comp) {
    if (left >= right) {
        return;
    }

    const std::size_t mid = left + (right - left) / 2;

    merge_sort(data, buffer, left, mid, comp);        // left
    merge_sort(data, buffer, mid + 1, right, comp);    // right

    merge(data, buffer, left, mid, right, comp);
}

template <typename T, typename Compare>
void merge(T* data, T* buffer, std::size_t left, std::size_t mid, std::size_t right, Compare comp) {
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = left;

    while (i <= mid && j <= right) {
        if (!comp(data[j], data[i])) {
            buffer[k++] = data[i++];
        } else {
            buffer[k++] = data[j++];
        }
    }

    while (i <= mid) {
        buffer[k++] = data[i++];
    }

    while (j <= right) {
        buffer[k++] = data[j++];
    }

    for (std::size_t idx = left; idx <= right; ++idx) {
        data[idx] = buffer[idx];
    }
}