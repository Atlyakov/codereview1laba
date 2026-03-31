#include "dp_utils.h"
#include <iostream>
//FIX ME:добавляем функцию проверки условий
bool validate_input(int k, int n) {
  if (k < 2 || k > 10) {
    std::cout << "Ошибка: K должно быть в диапазоне 2 <= K <= 10\n";
    return false;
  }
  if (n <= 1 || n >= 20) {
    std::cout << "Ошибка: N должно быть в диапазоне 1 < N < 20\n";
    return false;
  }
  if (k + n >= 26) {
    std::cout << "Ошибка: должно выполняться условие K + N < 26\n";
    return false;
  }
  return true;
}

//FIX ME: Выносим логику решения в отдельную функцию, запрет ведущего нуля
double count_valid_numbers(int k, int n) {
  std::vector<std::vector<double>> dp(n + 1, std::vector<double>(k, 0));

  for (int j = 1; j < k; ++j) {
    dp[1][j] = 1;
  }

  for (int i = 2; i <= n; ++i) {
    for (int j = 1; j < k; ++j) {
      dp[i][0] += dp[i - 1][j];
    }

    for (int j = 1; j < k; ++j) {
      for (int prev = 0; prev < k; ++prev) {
        dp[i][j] += dp[i - 1][prev];
      }
    }
  }

  double result = 0;
  for (int j = 0; j < k; ++j) {
    result += dp[n][j];
  }

  return result;
}
