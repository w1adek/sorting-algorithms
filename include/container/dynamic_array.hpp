#pragma once

#include <memory>
#include <cstddef>

template <typename T>
class DynamicArray {
    public:
        DynamicArray();
        
        void push_back(const T& value);

        T& operator[](std::size_t i);
        const T& operator[](std::size_t i) const;

        std::size_t size() const;
        std::size_t capacity() const;

        T* data();
        const T* data() const;

    private:
        void resize(std::size_t new_capacity);

        std::unique_ptr<T[]> _data;
        std::size_t _size = 0;
        std::size_t _capacity = 0;
};

#include "container/dynamic_array.tpp"