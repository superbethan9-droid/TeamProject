
#include "Sorting.h"
#include "inventory.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <utility>

namespace {
    const std::pair<const char*, int> catalog[] = {
        {"Torch", 5},
        {"Rusty Key", 10},
        {"Sword", 40},
        {"Shield", 30},
        {"Health Potion", 20},
        {"Ancient Map", 25},
        {"Gold Coins", 50},
        {"Treasure", 200}
    };

    bool before(const ValueItem& a, const ValueItem& b) {
        if (a.value != b.value)
            return a.value > b.value;
        return a.name < b.name;
    }

    void mergeRange(std::vector<ValueItem>& data,
                    std::vector<ValueItem>& scratch,
                    std::size_t begin, std::size_t end) {
        if (end - begin <= 1)
            return;

        std::size_t mid = begin + (end - begin) / 2;

        mergeRange(data, scratch, begin, mid);
        mergeRange(data, scratch, mid, end);

        std::size_t i = begin;
        std::size_t j = mid;

        for (std::size_t k = begin; k < end; ++k) {
            if (j == end ||
                (i < mid && before(data[i], data[j]))) {
                scratch[k] = data[i++];
            } else {
                scratch[k] = data[j++];
            }
        }

        for (std::size_t k = begin; k < end; ++k)
            data[k] = scratch[k];
    }

    std::vector<ValueItem> heldItems(
        InventoryHashTable& inventory) {

        std::vector<ValueItem> items;

        for (const auto& item : catalog) {
            Item* held = inventory.lookup(item.first);

            if (held != nullptr && held->quantity > 0) {
                items.push_back({
                    held->name,
                    item.second,
                    held->quantity
                });
            }
        }

        return items;
    }
}

int Sorting::itemValue(const std::string& name) {
    for (const auto& item : catalog) {
        if (name == item.first)
            return item.second;
    }

    return 0;
}

void Sorting::insertionSortItems(
    std::vector<ValueItem>& items) {

    for (std::size_t i = 1; i < items.size(); ++i) {
        ValueItem key = items[i];
        std::size_t j = i;

        while (j > 0 && before(key, items[j - 1])) {
            items[j] = items[j - 1];
            --j;
        }

        items[j] = key;
    }
}

void Sorting::mergeSortItems(
    std::vector<ValueItem>& items) {

    std::vector<ValueItem> scratch(items.size());
    mergeRange(items, scratch, 0, items.size());
}

void Sorting::insertionSortScores(
    std::vector<ScoreRow>& rows) {

    for (std::size_t i = 1; i < rows.size(); ++i) {
        ScoreRow key = rows[i];
        std::size_t j = i;

        while (j > 0 &&
               (key.points > rows[j - 1].points ||
                (key.points == rows[j - 1].points &&
                 key.label < rows[j - 1].label))) {

            rows[j] = rows[j - 1];
            --j;
        }

        rows[j] = key;
    }
}

void Sorting::showInventory(
    InventoryHashTable& inventory) {

    auto items = heldItems(inventory);
    insertionSortItems(items);

    std::cout << "\nInventory (highest value first):\n";

    if (items.empty())
        std::cout << "(empty)\n";

    for (const auto& item : items) {
        std::cout << item.name
                  << " x" << item.quantity
                  << " - " << item.value
                  << " each\n";
    }
}

void Sorting::showFinalScore(
    InventoryHashTable& inventory,
    int remainingHealth,
    int defeatedMonsters) {

    int loot = 0;

    for (const auto& item : heldItems(inventory))
        loot += item.value * item.quantity;

    int health = remainingHealth > 0
                     ? remainingHealth : 0;

    int monsterPoints = defeatedMonsters * 10;
    int total = loot + health + monsterPoints;

    std::cout << "\n=== SCORE BREAKDOWN ===\n";
    std::cout << "Inventory: " << loot << "\n";
    std::cout << "Monsters: " << monsterPoints << "\n";
    std::cout << "Health: " << health << "\n";
    std::cout << "TOTAL: " << total << "\n";

    std::vector<ScoreRow> leaderboard;
    std::ifstream in("scores.txt");

    ScoreRow row;

    while (in >> row.label >> row.points)
        leaderboard.push_back(row);

    leaderboard.push_back({"Player", total});

    std::ofstream out("scores.txt", std::ios::app);

    if (out)
        out << "Player " << total << "\n";
    else
        std::cout << "Warning: could not save score.\n";

    insertionSortScores(leaderboard);

    std::cout << "\n=== FINAL SCORE TABLE ===\n";

    for (std::size_t i = 0;
         i < leaderboard.size(); ++i) {

        std::cout << i + 1 << ". "
                  << leaderboard[i].label
                  << " - " << leaderboard[i].points
                  << "\n";
    }
}

void Sorting::compareSorts() {
    std::vector<ValueItem> a;

    for (int i = 0; i < 2500; ++i) {
        a.push_back({
            "Generated" + std::to_string(i),
            (i * 71) % 1001,
            1
        });
    }

    auto b = a;

    auto t1 = std::chrono::steady_clock::now();
    insertionSortItems(a);

    auto t2 = std::chrono::steady_clock::now();
    mergeSortItems(b);

    auto t3 = std::chrono::steady_clock::now();

    bool same = a.size() == b.size();

    for (std::size_t i = 0;
         same && i < a.size(); ++i) {

        same = a[i].name == b[i].name &&
               a[i].value == b[i].value;
    }

    std::cout << "Insertion sort: "
              << std::chrono::duration<double, std::milli>(
                     t2 - t1).count()
              << " ms\n";

    std::cout << "Merge sort: "
              << std::chrono::duration<double, std::milli>(
                     t3 - t2).count()
              << " ms\n";

    std::cout << "Matching results: "
              << (same ? "yes" : "NO") << "\n";
}
