#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
void remove_duplicates(std::vector<T>& v) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
}

int main() {
    std::cout << "[IN]: ";
    std::string line;
    std::getline(std::cin, line);

    std::istringstream iss(line);
    std::vector<int> v;
    int x;
    while (iss >> x) {
        v.push_back(x);
    }

    remove_duplicates(v);

    std::cout << "[OUT]: ";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? " " : "");
    }
    std::cout << std::endl;
    return 0;
}
