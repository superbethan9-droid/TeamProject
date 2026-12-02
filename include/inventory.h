#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <vector> // 1. Added for getAllItems()

struct Item
{
    std::string name;
    std::string description;
    int quantity;
    int value;      // 2. Added item-value field for sorting & saving
    Item* next;
};

class InventoryHashTable
{
private:
    static const int TABLE_SIZE = 101;

    Item* table[TABLE_SIZE];

    int hashFunction(const std::string& key);

public:
    InventoryHashTable();
    ~InventoryHashTable();

    // 3. Added optional 'value' parameter (defaults to 0 so old 2- or 3-argument calls still compile)
    void insert(const std::string& name,
                const std::string& desc,
                int qty = 1,
                int value = 0);

    Item* lookup(const std::string& name);

    bool removeItem(const std::string& name,
                    int qty = 1);

    void displayInventory();

    void clear();

    // 4. Added helper to export items for Person 3's sorting and Save/Load
    std::vector<Item> getAllItems() const;
};

#endif
