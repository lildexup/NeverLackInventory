
#pragma once
#include "Item.h"
#include <vector>
#include <string>

class Inventory
{
private:
    std::vector<Item> items;

public:
    bool addItem(const Item& newItem);
    void displayItems() const;
    const Item* findItem(int itemId) const;
    std::vector<Item> findItemsByName(const std::string& query) const;
    std::vector<Item> findLowStock(int maximumQuantity) const;
    bool searchItem(int itemId) const;
    bool updateQuantity(int itemId, int newQuantity);
    bool saveToCsv(const std::string& filename) const;
    bool loadFromCsv(const std::string& filename, std::string& errorMessage);
};
