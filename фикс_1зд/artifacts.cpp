#include "artifacts.h"
#include <iostream>

// Восстановление выбранного набора артефактов по таблице dp.
// FiX_ME: Название функции в соответствии с Google Style +
void select_arts(
  std::vector<std::vector<int>>* dp,
  int k,
  int s,
  const std::vector<int>& weights,
  const std::vector<int>& time) {
  if (k == 0 || s == 0) {
    return;
  }
  if ((*dp)[k][s] == (*dp)[k - 1][s]) {
    select_arts(dp, k - 1, s, weights, time);
  } else {
    std::cout << k << ' ';
    select_arts(dp, k - 1, s - weights[k], weights, time);
  }
}