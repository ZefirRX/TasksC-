#include <iostream>
#include <vector>

// Версия для обычных значений
template <typename T>
T square(const T& x) {
    return x * x;
}

// Версия для векторов: возводит в квадрат каждый элемент
template <typename T>
std::vector<T> square(const std::vector<T>& v) {
    std::vector<T> result;
    result.reserve(v.size());
    for (const T& item : v) {
        result.push_back(square(item));
    }
    return result;
}

int main() {
    std::cout << "[IN]: 4" << std::endl;
    std::cout << "[OUT]: " << square(4) << std::endl;

    std::vector<int> v = { -1, 4, 8 };
    std::cout << "[IN]: ";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << std::endl;

    std::vector<int> r = square(v);
    std::cout << "[OUT]: ";
    for (size_t i = 0; i < r.size(); ++i) {
        std::cout << r[i] << (i + 1 < r.size() ? ", " : "");
    }
    std::cout << std::endl;
    return 0;
}
