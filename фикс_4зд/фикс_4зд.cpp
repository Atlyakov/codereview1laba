#include <Windows.h>
#include <iostream>
#include <string>
#include "calc.h"
// FIX_ME: Неиспользуем usingnamespace
int main() {
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);

  std::string s;
  std::cout << "Введите выражение: ";
  std::getline(std::cin, s);

  size_t pos = 0;
  int result = calc(s, pos);

  std::cout << "Полученный результат: " << result << std::endl;

  return 0;
}
