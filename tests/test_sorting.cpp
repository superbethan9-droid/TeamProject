#include "Sorting.h"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::vector<ValueItem> items = {
        {"Sword", 40, 1},
        {"Treasure", 200, 1},
        {"Torch", 5, 1},
        {"Shield", 30, 1}
    };

    auto mergedItems = items;

    Sorting::insertionSortItems(items);
    Sorting::mergeSortItems(mergedItems);

    assert(items[0].name == "Treasure");
    assert(items[1].name == "Sword");
    assert(items[2].name == "Shield");
    assert(items[3].name == "Torch");

    for (std::size_t i = 0; i < items.size(); ++i) {
        assert(items[i].name == mergedItems[i].name);
    }

    std::vector<ScoreRow> scores = {
        {"Player1", 40},
        {"Player2", 200},
        {"Player3", 100}
    };

    Sorting::insertionSortScores(scores);

    assert(scores[0].points == 200);
    assert(scores[1].points == 100);
    assert(scores[2].points == 40);

    std::cout << "PASS: Inventory and score sorting\n";

    Sorting::compareSorts();

    return 0;
}
