#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>

int main() {
    const std::string first_text = "чай кофе молоко";
    const std::string second_text = "кофе сок молоко кофе";

    std::istringstream first(first_text);
    std::istringstream second(second_text);

    std::unordered_set<std::string> first_words;
    for (std::string word; first >> word;) {
        first_words.insert(word);
    }

    std::cout << "Общие слова:\n";
    for (std::string word; second >> word;) {
        // Удаляем найденное слово, чтобы вывести его только один раз.
        if (first_words.erase(word) != 0) {
            std::cout << word << '\n';
        }
    }
}