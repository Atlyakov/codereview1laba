#include <string>

// FIX_ME: имя функции должно быть lower_case_with_underscores
// старый код: num
// новый код: parse_number
int parse_number(const std::string& s, size_t& pos);

// Пропуск символов до target (рекурсивно, без циклов)
void skip_until(const std::string& s, size_t& pos, char target);

// Основная рекурсивная функция вычисления выражения
int calc(const std::string& s, size_t& pos);
