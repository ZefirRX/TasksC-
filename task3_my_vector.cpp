#include <iostream>
#include <stdexcept>
#include <utility>

template <typename T>
class my_vector {
public:
    my_vector() : data_(nullptr), size_(0), capacity_(0) {}

    my_vector(const my_vector& other)
        : data_(other.capacity_ ? new T[other.capacity_] : nullptr),
          size_(other.size_), capacity_(other.capacity_) {
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    my_vector(my_vector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // Один оператор для копирования и перемещения (параметр по значению)
    my_vector& operator=(my_vector other) {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        return *this;
    }

    ~my_vector() {
        delete[] data_;
    }

    T& at(int index) {
        check_index(index);
        return data_[index];
    }

    const T& at(int index) const {
        check_index(index);
        return data_[index];
    }

    void push_back(T value) {
        if (size_ == capacity_) {
            grow(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data_[size_++] = std::move(value);
    }

    int size() const { return size_; }
    int capacity() const { return capacity_; }

private:
    void check_index(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("Неверный индекс элемента");
        }
    }

    void grow(int new_capacity) {
        T* new_data = new T[new_capacity];
        for (int i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    T* data_;
    int size_;
    int capacity_;
};

int main() {
    try {
        my_vector<int> v;
        for (int i = 1; i <= 10; ++i) {
            v.push_back(i * 10);
            std::cout << "size = " << v.size() << ", capacity = " << v.capacity() << std::endl;
        }
        std::cout << v.at(3) << std::endl;

        my_vector<int> copy = v;
        copy.at(0) = 999;
        std::cout << v.at(0) << " " << copy.at(0) << std::endl;

        std::cout << v.at(10) << std::endl; // исключение
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << std::endl;
    }
    return 0;
}
