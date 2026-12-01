
#include "Inventory.h"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cmath>
#include <sstream>
bool Inventory::addItem(const Item& newItem)
{
    for (const Item& item : items)
    {
        if (item.getId() == newItem.getId())
        {
            return false;
        }
    }

    items.push_back(newItem);
    return true;
}

void Inventory::displayItems() const
{
    if (items.empty())
    {
        std::cout << "Inventory is empty.\n";
        return;
    }

    for (const Item& item : items)
    {
        item.display();
        std::cout << "--------------------\n";
    }
}

bool Inventory::searchItem(int itemId) const
{
    for (const Item& item : items)
    {
        if (item.getId() == itemId)
        {
            item.display();
            return true;
        }
    }

    return false;
}

bool Inventory::updateQuantity(int itemId, int newQuantity)
{
    if (newQuantity < 0)
    {
        return false;
    }

    for (Item& item : items)
    {
        if (item.getId() == itemId)
        {
            item.setQuantity(newQuantity);
            return true;
        }
    }

    return false;
}
bool Inventory::saveToCsv(const std::string& filename) const
{
    const std::string temporaryFile = filename + ".tmp";
    std::ofstream output(temporaryFile);
    if (!output)
        return false;

    output << "id,name,quantity,price\n";
    output << std::setprecision(std::numeric_limits<double>::max_digits10);

    for (const Item& item : items)
    {
        output << item.getId() << ",\"";

        for (char character : item.getName())
        {
            if (character == '"')
                output << '"';
            output << character;
        }

        output << "\"," << item.getQuantity() << ','
            << item.getPrice() << '\n';
    }

    output.close();
    if (!output)
        return false;

    std::error_code error;
    std::filesystem::rename(temporaryFile, filename, error);
    return !error;
}
bool Inventory::loadFromCsv(const std::string& filename)
{
    std::ifstream input(filename);
    std::string line;

    if (!std::getline(input, line) || line != "id,name,quantity,price")
        return false;

    Inventory loaded;

    while (std::getline(input, line))
    {
        std::istringstream row(line);
        int id = 0;
        if (!(row >> id) || row.get() != ',' || row.get() != '"')
            return false;

        std::string name;
        char character;
        bool nameClosed = false;

        while (row.get(character))
        {
            if (character == '"')
            {
                if (row.peek() != '"')
                {
                    nameClosed = true;
                    break;
                }
                row.get(); // A doubled quote represents one quote in the name.
            }
            name += character;
        }

        int quantity = 0;
        double price = 0.0;
        if (!nameClosed || row.get() != ',' || !(row >> quantity)
            || row.get() != ',' || !(row >> price))
            return false;

        row >> std::ws;
        if (!row.eof() || id <= 0 || quantity < 0 || price < 0
            || !std::isfinite(price)
            || name.find_first_not_of(" \t") == std::string::npos)
            return false;

        if (!loaded.addItem(Item(id, name, quantity, price)))
            return false;
    }

    if (input.bad())
        return false;

    items.swap(loaded.items);
    return true;
}