#include <iostream>
#include <locale>
#include "dp_utils.h"
//FIX ME: Не используем usingnamespace
int main() {
    std::setlocale(LC_ALL, "ru");

    int k, n;
    std::cout << "Введите K и N: ";
    std::cin >> k >> n;

    if (!validate_input(k, n)) {
        return 0;
    }

    double result = count_valid_numbers(k, n);
    std::cout << "Ответ: " << result << std::endl;

    return 0;
}
