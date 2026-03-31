#include "calc.h"
#include <iostream>

// FIX_ME: раньше использовался цикл while
// старый код:
// while (pos < s.length() && s[pos] != target) pos++;
// новый код: рекурсивный пропуск
void skip_until(const std::string& s, size_t& pos, char target) {
  if (pos >= s.length() || s[pos] == target) {
    return;
  }
  pos++;
  skip_until(s, pos, target);
}

// FIX_ME: раньше использовался цикл while для чтения числа
// старый код:
// while (isdigit(s[pos])) { number = number * 10 + ... }
// новый код: рекурсивный разбор числа
int parse_number(const std::string& s, size_t& pos) {
  if (pos >= s.length() || s[pos] < '0' || s[pos] > '9') {
    return 0;
  }

  int digit = s[pos] - '0';
  pos++;

  return digit + 10 * parse_number(s, pos);
}

int calc(const std::string& s, size_t& pos) {
  if (s[pos] >= '0' && s[pos] <= '9') {
    return parse_number(s, pos);
  }

  if (s[pos] == 'M' || s[pos] == 'm') {
    char op = s[pos];
    pos++;

    // FIX_ME: раньше был цикл while для поиска '('
    skip_until(s, pos, '(');
    pos++;

    int left = calc(s, pos);

    // FIX_ME: раньше был цикл while для поиска ','
    skip_until(s, pos, ',');
    pos++;

    int right = calc(s, pos);

    // FIX_ME: раньше был цикл while для поиска ')'
    skip_until(s, pos, ')');
    pos++;

    return (op == 'M')
               ? (left > right ? left : right)
               : (left < right ? left : right);
  }

  if (s[pos] == '(') {
    pos++;
    int result = calc(s, pos);

    // FIX_ME: раньше не было проверки выхода за границы
    if (pos < s.length() && s[pos] == ')') {
      pos++;
    }
    return result;
  }
  return 0;
}
