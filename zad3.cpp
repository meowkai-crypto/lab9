#include <iostream>

int main() {
    long long current = 0;
    long long next = 1;

    std::cout << "Первые 10 чисел Фибоначчи:\n";

    for (int i = 0; i < 10; ++i) {
        std::cout << current << (i == 9 ? '\n' : ' ');

        const long long sum = current + next;
        current = next;
        next = sum;
    }
}