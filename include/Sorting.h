#ifndef SORTING_H
#define SORTING_H
#include <string>
#include <vector>

class InventoryHashTable;
struct ValueItem {
  std::string name;
  int value;
  int quantity;
};

struct ScoreRow {
  std::string label;
  int points;
};

namespace Sorting {
  int itemValue(const std::string& name);
  void insertionSortItems(std::vector<ValueItem>& items);
  void mergeSortItems(std::vector<ValueItem>& items);
  void insertionSortScores(std::vector<ScoreRow>& rows);
  void showInventory(InventoryHashTable& inventory);
  void showFinalScore(InventoryHashTable& inventory,
		      int remainingHealth,
		      int defeatedMonsters);
  void compareSorts();
}
#endif
