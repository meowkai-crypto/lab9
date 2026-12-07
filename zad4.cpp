#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>

char32_t read_utf8(const std::string& text, std::size_t& position) {
    const auto first = static_cast<unsigned char>(text[position++]);
    if (first < 0x80) {
        return first;
    }
    if (first < 0xC2 || first > 0xF4) {
        throw std::invalid_argument("Некорректный UTF-8");
    }

    // По первому байту определяем длину символа и извлекаем его начальные биты.
    const int extra = first < 0xE0 ? 1 : (first < 0xF0 ? 2 : 3);
    char32_t letter = first & (0x7F >> (extra + 1));
    for (int i = 0; i < extra; ++i) {
        if (position == text.size()) {
            throw std::invalid_argument("Неполный символ UTF-8");
        }
        const auto byte = static_cast<unsigned char>(text[position++]);
        if ((byte & 0xC0) != 0x80) {
            throw std::invalid_argument("Некорректный UTF-8");
        }
        letter = (letter << 6) | (byte & 0x3F);
    }

    // Отклоняем избыточные последовательности и недопустимые коды Unicode.
    const char32_t minimum[] = {0, 0x80, 0x800, 0x10000};
    if (letter < minimum[extra] || letter > 0x10FFFF ||
        (letter >= 0xD800 && letter <= 0xDFFF)) {
        throw std::invalid_argument("Некорректный UTF-8");
    }
    return letter;
}

char32_t to_lower(char32_t letter) {
    if (letter >= U'A' && letter <= U'Z') {
        return letter - U'A' + U'a';
    }
    if (letter >= U'А' && letter <= U'Я') {
        return letter - U'А' + U'а';
    }
    return letter == U'Ё' ? U'ё' : letter;
}

bool is_letter(char32_t letter) {
    return (letter >= U'a' && letter <= U'z') ||
           (letter >= U'а' && letter <= U'я') ||
           letter == U'ё';
}

std::size_t count_unique_words(const std::string& text) {
    std::unordered_set<std::u32string> unique_words;
    std::u32string word;

    for (std::size_t position = 0; position < text.size();) {
        const char32_t letter = to_lower(read_utf8(text, position));
        if (is_letter(letter)) {
            word += letter;
        } else if (!word.empty()) {
            unique_words.insert(word);
            word.clear();
        }
    }

    if (!word.empty()) {
        unique_words.insert(word);
    }
    return unique_words.size();
}

int main() {
    std::cout << "Введите текст:\n";

    std::string input;
    if (!std::getline(std::cin, input) && !std::cin.eof()) {
        std::cerr << "Ошибка чтения текста.\n";
        return 1;
    }

    try {
        const auto count = count_unique_words(input);
        std::cout << "Количество уникальных слов: " << count << '\n';
    } catch (const std::invalid_argument&) {
        std::cerr << "Ошибка: введите текст в кодировке UTF-8.\n";
        return 1;
    }
}
