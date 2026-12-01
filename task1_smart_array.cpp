#include <iostream>
#include <stdexcept>

class smart_array {
public:
    explicit smart_array(int size) : capacity_(size), count_(0), data_(nullptr) {
        if (size <= 0) {
            throw std::invalid_argument("Размер массива должен быть положительным");
        }
        data_ = new int[capacity_];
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
    int capacity_; // сколько элементов выделено
    int count_;    // сколько элементов реально добавлено
    int* data_;
};

int main() {
    try {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.add_element(14);
        arr.add_element(15);
        std::cout << arr.get_element(1) << std::endl;
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << std::endl;
    }
    return 0;
}
