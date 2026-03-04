#include <initializer_list>

template<typename T, std::size_t size = 0>
class Array {
public:
    Array() {
        for (std::size_t i = 0; i < size; ++i) {
            data_[i] = T();
        }
    }

    Array(std::initializer_list<T> data) {
        std::copy(data.begin(), data.end(), data_);
    }

    Array(const Array& other) {
        std::copy(other.data_, other.data_ + size, data_);
    }

    Array(Array&& other) noexcept {
        std::move(other.data_, other.data_ + size, data_);
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            std::copy(other.data_, other.data_ + size, data_);
        }
        return *this;
    }

    Array& operator=(Array&& other) noexcept {
        if (this != &other) {
            std::move(other.data_, other.data_ + size, data_);
        }
        return *this;
    }

    ~Array() {

    }

    T& Front() {
        return data_[0];
    }

    const T& Front() const {
        return data_[0];
    }

    T& Back() {
        return data_[size - 1];
    }

    const T& Back() const {
        return data_[size - 1];
    }

    T* begin() {
        return data_;
    }

    const T* cbegin() const {
        return data_;
    }

    T* end() {
        return data_ + size;
    }

    const T* cend() const {
        return data_ + size;
    }

    T& operator[](size_t idx) {
        return data_[idx];
    }

    const T& operator[](size_t idx) const {
        return data_[idx];
    }

    friend bool operator==(const Array& lhs, const Array& rhs) {
        for (size_t i = 0; i < size; ++i) {
            if (lhs.data_[i] != rhs.data_[i]) return false;
        }
        return true;
    }

    friend bool operator!=(const Array& lhs, const Array& rhs) {
        return !(lhs == rhs);
    }

    friend bool operator<(const Array& lhs, const Array& rhs) {
        for (size_t idx = 0; idx < size; ++idx) {
            if (lhs[idx] < rhs[idx]) return true;
            if (rhs[idx] < lhs[idx]) return false;
        }
        return false;
    }

    friend bool operator<=(const Array& lhs, const Array& rhs) {
        return (lhs == rhs || lhs < rhs);
    }

    friend bool operator>(const Array& lhs, const Array& rhs) {
        return !(lhs <= rhs);
    }

    friend bool operator>=(const Array& lhs, const Array& rhs) {
        return !(lhs < rhs);
    }

    bool Empty() const {
        return size == 0;
    }

    size_t Size() const {
        return size;
    }

    void Fill(const T& value) {
        for (size_t i = 0; i < size; ++i) {
            data_[i] = value;
        }
    }

    void Swap(Array& other) {
        for (size_t i = 0; i < size; ++i) {
            std::swap(data_[i], other.data_[i]);
        }
    }

    T* Data() {
        return data_;
    }

    const T* Data() const {
        return data_;
    }

private:
    T data_[size];
};

template<typename T, std::size_t size>
void swap(Array<T, size>& lhs, Array<T, size>& rhs) {
    lhs.Swap(rhs);
}

template<std::size_t idx, typename T, std::size_t size>
T& get(Array<T, size>& array) {
    return array[idx];
}

template<std::size_t idx, typename T, std::size_t size>
T get(Array<T, size>&& array) {
    return std::move(array[idx]);
}

template<std::size_t idx, typename T, std::size_t size>
const T& get(const Array<T, size>& array) {
    return array[idx];
}
