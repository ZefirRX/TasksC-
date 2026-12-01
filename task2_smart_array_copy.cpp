#include <iostream>
#include <stdexcept>
#include <utility>

class smart_array {
public:
    explicit smart_array(int size) : capacity_(size), count_(0), data_(nullptr) {
        if (size <= 0) {
            throw std::invalid_argument("Размер массива должен быть положительным");
        }
        data_ = new int[capacity_];
    }

    // Конструктор копирования: глубокая копия данных
    smart_array(const smart_array& other)
        : capacity_(other.capacity_), count_(other.count_), data_(new int[other.capacity_]) {
        for (int i = 0; i < count_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    // Оператор присваивания (copy-and-swap): безопасен при самоприсваивании
    // и при исключении во время выделения памяти
    smart_array& operator=(const smart_array& other) {
        if (this != &other) {
            smart_array tmp(other); // глубокая копия
            std::swap(capacity_, tmp.capacity_);
            std::swap(count_, tmp.count_);
            std::swap(data_, tmp.data_);
        } // tmp уничтожается и освобождает старую память
        return *this;
    }

    ~smart_array() {
        delete[] data_;
    }

    void add_element(int value) {
        if (count_ >= capacity_) {
            throw std::out_of_range("Массив заполнен: нельзя добавить новый элемент");
        }
        data_[count_++] = value;
    }

    int get_element(int index) const {
        if (index < 0 || index >= count_) {
            throw std::out_of_range("Неверный индекс элемента");
        }
        return data_[index];
    }

private:
    int capacity_;
    int count_;
    int* data_;
};

int main() {
    try {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);

        smart_array new_array(2);
        new_array.add_element(44);
        new_array.add_element(34);

        arr = new_array;

        std::cout << arr.get_element(0) << std::endl; // 44
        std::cout << arr.get_element(1) << std::endl; // 34
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << std::endl;
    }
    return 0;
}
