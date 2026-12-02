#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class table {
public:
    table(int rows, int cols)
        : rows_(rows), cols_(cols) {
        if (rows <= 0 || cols <= 0) {
            throw std::invalid_argument("Размеры таблицы должны быть положительными");
        }
        data_.resize(static_cast<size_t>(rows) * cols);
    }

    // Возвращаем указатель на начало строки, к нему применяется второй []
    T* operator[](int row) {
        check_row(row);
        return data_.data() + static_cast<size_t>(row) * cols_;
    }

    const T* operator[](int row) const {
        check_row(row);
        return data_.data() + static_cast<size_t>(row) * cols_;
    }

    // Размер таблицы: {строки, столбцы}
    std::pair<int, int> Size() const {
        return { rows_, cols_ };
    }

private:
    void check_row(int row) const {
        if (row < 0 || row >= rows_) {
            throw std::out_of_range("Неверный индекс строки");
        }
    }

    int rows_;
    int cols_;
    std::vector<T> data_;
};

int main() {
    auto test = table<int>(2, 3);
    test[0][0] = 4;
    std::cout << test[0][0] << std::endl; // выводит 4

    const table<int>& ctest = test;
    std::cout << ctest[0][0] << std::endl;

    auto size = test.Size();
    std::cout << size.first << " x " << size.second << std::endl;
    return 0;
}
