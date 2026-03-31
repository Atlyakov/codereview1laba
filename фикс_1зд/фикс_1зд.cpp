#include <iostream>
#include <fstream>
#include <vector>
#include <Windows.h>
#include "artifacts.h"
// FiX_ME: Вместо using namespace std лучше использовать префиксы std::.
// using namespace std

int main() {
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);

  std::ifstream input("1.1.txt");
  if (!input.is_open()) {
    std::cerr << "Ошибка при открытии файла\n";
    return 1;
  }

  int n;
  int z;
  input >> n >> z;

  // Веса и налоги с 1-based индексацией.
  std::vector<int> weights(n + 1);   // weights[1..n]
  std::vector<int> tax(n + 1);       // tax[1..n]

  for (int i = 1; i <= n; ++i) {
    input >> weights[i];
  }

  for (int i = 1; i <= n; ++i) {
    input >> tax[i];
  }

  input.close();

  // Вычисляем максимальный возможный суммарный вес.
  int max_weight = 0;
  for (int w : weights) {
    max_weight += w;
  }

  // FIX_ME: в оригинале фиксировалось 999, сейчас — `kInf` с комментарием.
  // старый код:
  // vector<vector<int>> dp(N + 1, vector<int>(max_weight + 1, 999));
  // for (int i = 0; i <= N; i++) {
  //     dp[i][0] = 0;
  // }
  // новый код:
  const int kInf = 1000000000;

  std::vector<std::vector<int>> dp(
    n + 1, std::vector<int>(max_weight + 1, kInf));

  for (int k = 0; k <= n; ++k) {
    dp[k][0] = 0;
  }

  // Заполняем dp по классической схеме задачи о рюкзаке.
  for (int k = 1; k <= n; ++k) {
    for (int s = 1; s <= max_weight; ++s) {
      if (s >= weights[k] && dp[k - 1][s - weights[k]] != kInf) {
        dp[k][s] = std::min(
          dp[k - 1][s],
          dp[k - 1][s - weights[k]] + tax[k]);
      } else {
        dp[k][s] = dp[k - 1][s];
      }
    }
  }

  // FIX_ME: раньше min_time было равно 9999, теперь используем kInf.
  // старый код:
  // int min_time = 9999;
  // новый код:
  int min_time = kInf;
  int total_weight = 0;

  for (int s = z + 1; s <= max_weight; ++s) {
    if (dp[n][s] < min_time) {
      min_time = dp[n][s];
      total_weight = s;
    }
  }

  // FIX_ME: в оригинале не было явной проверки отсутствия решения,
  // новый код:
  if (min_time == kInf) {
    std::cerr << "Нет допустимого решения (не удалось превысить вес "
              << z << " кг)\n";
    return 1;
  }

  std::cout << "Выбранные артефакты -> ";
  select_arts(&dp, n, total_weight, weights, tax);
  std::cout << '\n';

  std::cout << "Суммарный вес -> " << total_weight << " кг\n";
  std::cout << "Общее налоговое бремя -> " << min_time << '\n';

  return 0;
}