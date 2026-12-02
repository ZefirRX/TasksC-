#include <algorithm>
#include <iostream>
#include <vector>

class counter {
public:
    counter() : sum_(0), count_(0) {}

    void operator()(int x) {
        if (x % 3 == 0) {
            sum_ += x;
            ++count_;
        }
    }

    int get_sum() const { return sum_; }
    int get_count() const { return count_; }

private:
    int sum_;
    int count_;
};

int main() {
    std::vector<int> numbers = { 4, 1, 3, 6, 25, 54 };

    // for_each возвращает копию функтора с накопленным состоянием
    counter c = std::for_each(numbers.begin(), numbers.end(), counter());

    std::cout << "[IN]: 4 1 3 6 25 54" << std::endl;
    std::cout << "[OUT]: get_sum() = " << c.get_sum() << std::endl;
    std::cout << "[OUT]: get_count() = " << c.get_count() << std::endl;
    return 0;
}
