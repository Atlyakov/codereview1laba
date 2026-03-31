#include <vector>

// Восстановление выбранного набора артефактов по таблице dp.
// FiX_ME: Название функции в соответствии с Google Style +
void select_arts(
  std::vector<std::vector<int>>* dp,
  int k,
  int s,
  const std::vector<int>& weights,
  const std::vector<int>& time);