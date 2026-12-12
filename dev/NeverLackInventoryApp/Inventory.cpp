
#include "Inventory.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cmath>
#include <sstream>

namespace
{
    template <typename Items>
    auto findById(Items& items, int id)
    {
        return std::find_if(items.begin(), items.end(), [id](const Item& item)
        {
            return item.getId() == id;
        });
    }

    std::string lowercase(std::string text)
    {
        for (char& character : text)
            character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));

        return text;
    }
}

bool Inventory::addItem(const Item& newItem)
{
    if (findItem(newItem.getId()) != nullptr)
        return false;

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

const Item* Inventory::findItem(int itemId) const
{
    const auto item = findById(items, itemId);
    return item == items.end() ? nullptr : &*item;
}

std::vector<Item> Inventory::findItemsByName(const std::string& query) const
{
    std::vector<Item> matches;
    if (query.empty())
        return matches;

    const std::string searchText = lowercase(query);
    for (const Item& item : items)
    {
        if (lowercase(item.getName()).find(searchText) != std::string::npos)
            matches.push_back(item);
    }

    return matches;
}

std::vector<Item> Inventory::findLowStock(int maximumQuantity) const
{
    std::vector<Item> matches;
    for (const Item& item : items)
    {
        if (item.getQuantity() <= maximumQuantity)
            matches.push_back(item);
    }

    return matches;
}

bool Inventory::searchItem(int itemId) const
{
    const Item* item = findItem(itemId);
    if (item == nullptr)
        return false;

    item->display();
    return true;
}

bool Inventory::updateQuantity(int itemId, int newQuantity)
{
    if (newQuantity < 0)
    {
        return false;
    }

    const auto item = findById(items, itemId);
    if (item == items.end())
        return false;

    item->setQuantity(newQuantity);
    return true;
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
bool Inventory::loadFromCsv(const std::string& filename, std::string& errorMessage)
{
    errorMessage.clear();
    std::ifstream input(filename);
    if (!input)
    {
        errorMessage = "Could not open the file for reading.";
        return false;
    }

    std::string line;
    std::getline(input, line);
    if (!line.empty() && line.back() == '\r')
        line.pop_back();

    if (line != "id,name,quantity,price")
    {
        errorMessage = "Expected the header id,name,quantity,price on line 1.";
        return false;
    }

    Inventory loaded;
    std::size_t lineNumber = 1;

    while (std::getline(input, line))
    {
        ++lineNumber;
        const std::string location = " on line " + std::to_string(lineNumber) + ".";
        std::istringstream row(line);
        int id = 0;
        if (!(row >> id) || row.get() != ',' || row.get() != '"')
        {
            errorMessage = "Expected a product ID and quoted name" + location;
            return false;
        }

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
        {
            errorMessage = "Incomplete or invalid product record" + location;
            return false;
        }

        row >> std::ws;
        if (!row.eof() || id <= 0 || quantity < 0 || price < 0
            || !std::isfinite(price)
            || name.find_first_not_of(" \t") == std::string::npos)
        {
            errorMessage = "Invalid product values" + location;
            return false;
        }

        if (!loaded.addItem(Item(id, name, quantity, price)))
        {
            errorMessage = "Duplicate product ID " + std::to_string(id) + location;
            return false;
        }
    }

    if (input.bad())
    {
        errorMessage = "Stopped reading after line " + std::to_string(lineNumber) + ".";
        return false;
    }

    items.swap(loaded.items);
    return true;
}
