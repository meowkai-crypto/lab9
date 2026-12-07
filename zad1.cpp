#include <iostream>
#include <map>
#include <sstream>
#include <string>

int main() {
    std::string text = "Python это круто. Python прост. Python мощен!";

    for (char& ch : text) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        } else if (ch == '.' || ch == ',' || ch == '!' || ch == '?') {
            ch = ' ';
        }
    }

    std::map<std::string, int> frequencies;
    std::istringstream input(text);
    for (std::string word; input >> word;) {
        ++frequencies[word];
    }

    std::string most_frequent;
    int max_count = 0;
    for (const auto& [word, count] : frequencies) {
        if (count > max_count) {
            most_frequent = word;
            max_count = count;
        }
    }

    std::cout << "Самое частое слово: " << most_frequent
              << " (" << max_count << " раза)\n";
}