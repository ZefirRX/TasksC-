#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::string text;
    std::getline(std::cin, text);

    std::map<char, int> freq;
    for (char c : text) {
        ++freq[c];
    }

    std::vector<std::pair<char, int>> items(freq.begin(), freq.end());

    // По убыванию частоты; при равной частоте — по возрастанию кода символа
    std::sort(items.begin(), items.end(),
        [](const std::pair<char, int>& a, const std::pair<char, int>& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });

    std::cout << "[OUT]:" << std::endl;
    for (const auto& item : items) {
        std::cout << item.first << ": " << item.second << std::endl;
    }
    return 0;
}
