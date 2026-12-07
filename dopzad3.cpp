#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

std::vector<std::vector<int>> make_batches(
    const std::vector<int>& numbers, std::size_t size
) {
    if (size == 0) {
        throw std::invalid_argument("Размер группы должен быть положительным");
    }

    std::vector<std::vector<int>> batches;
    for (std::size_t start = 0; start < numbers.size();) {
        const auto end = start + std::min(size, numbers.size() - start);
        batches.emplace_back(numbers.begin() + start, numbers.begin() + end);
        start = end;
    }

    return batches;
}

int main() {
    const std::vector<int> numbers = {1, 2, 3, 4, 5};

    for (const auto& batch : make_batches(numbers, 2)) {
        for (std::size_t i = 0; i < batch.size(); ++i) {
            std::cout << batch[i] << (i + 1 == batch.size() ? '\n' : ' ');
        }
    }
}