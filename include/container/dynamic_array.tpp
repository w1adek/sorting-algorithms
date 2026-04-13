template <typename T>
DynamicArray<T>::DynamicArray() = default;

template <typename T>
DynamicArray<T>::~DynamicArray() = default;

template <typename T>
T& DynamicArray<T>::operator[](std::size_t i) {
    return _data[i];
}

template <typename T>
const T& DynamicArray<T>::operator[](std::size_t i) const {
    return _data[i];
}

template <typename T>
std::size_t DynamicArray<T>::size() const {
    return _size;
}

template <typename T>
std::size_t DynamicArray<T>::capacity() const {
    return _capacity;
}

template <typename T>
T* DynamicArray<T>::data() {
    return _data.get();
}

template <typename T>
const T* DynamicArray<T>::data() const {
    return _data.get();
}

template <typename T>
void DynamicArray<T>::push_back(const T& value) {
    std::size_t new_capacity;

    if (_size == _capacity) {
        if (_capacity == 0) {
            new_capacity = 1;
        } else {
            new_capacity = _capacity * 2;
        }

        resize(new_capacity);
    }

    _data[_size] = value;
    ++_size;
}

template <typename T>
void DynamicArray<T>::resize(std::size_t new_capacity) {
    if (new_capacity <= _capacity) {
        return;
    }

    auto new_data = std::make_unique<T[]>(new_capacity);

    for (std::size_t i = 0; i < _size; ++i) {
        new_data[i] = _data[i];
    }

    _data = std::move(new_data);
    _capacity = new_capacity;
}