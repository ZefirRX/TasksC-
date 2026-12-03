#include <functional>
#include <iostream>
#include <set>

int main() {
    int n = 0;
    std::cin >> n;

    // set хранит только уникальные значения, greater — порядок по убыванию
    std::set<int, std::greater<int>> numbers;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        numbers.insert(x);
    }

    std::cout << "[OUT]:" << std::endl;
    for (int x : numbers) {
        std::cout << x << std::endl;
    }
    return 0;
}
