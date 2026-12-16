#include <filesystem>
#include "Application.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>

namespace
{
    void displayProducts(const std::vector<Item>& products)
    {
        for (const Item& item : products)
        {
            item.display();
            std::cout << "--------------------\n";
        }
    }

    bool readInt(const std::string& prompt, int& value)
    {
        std::string line;

        while (true)
        {
            std::cout << prompt;

            if (!std::getline(std::cin, line))
                return false;

            try
            {
                std::size_t consumed = 0;
                const int number = std::stoi(line, &consumed);

                if (line.find_first_not_of(" \t\n\r\f\v", consumed) == std::string::npos)
                {
                    value = number;
                    return true;
                }

                std::cout << "Please enter a valid whole number.\n";
            }
            catch (const std::invalid_argument&)
            {
                std::cout << "Please enter a valid whole number.\n";
            }
            catch (const std::out_of_range&)
            {
                std::cout << "That number is too large or too small.\n";
            }
        }
    }

    bool readDouble(const std::string& prompt, double& value)
    {
        std::string line;

        while (true)
        {
            std::cout << prompt;

            if (!std::getline(std::cin, line))
                return false;

            try
            {
                std::size_t consumed = 0;
                const double price = std::stod(line, &consumed);

                if (std::isfinite(price)
                    && line.find_first_of("xX") >= consumed
                    && line.find_first_not_of(" \t\n\r\f\v", consumed) == std::string::npos)
                {
                    value = price;
                    return true;
                }

                std::cout << "Please enter a valid price.\n";
            }
            catch (const std::invalid_argument&)
            {
                std::cout << "Please enter a valid price.\n";
            }
            catch (const std::out_of_range&)
            {
                std::cout << "That price is outside the supported range.\n";
            }
        }
    }
}

void Application::showMenu() const
{
    std::cout << "\n================================\n";
    std::cout << "   NEVERLACK INVENTORY MANAGER\n";
    std::cout << "================================\n";
    std::cout << "1. Add Product\n";
    std::cout << "2. View Inventory\n";
    std::cout << "3. Search Product\n";
    std::cout << "4. Update Stock\n";
    std::cout << "5. Exit\n";
    std::cout << "6. Search Products by Name\n";
    std::cout << "7. Low-Stock Report\n";
}

void Application::addProduct()
{
    int id;
    int quantity;
    double price;
    std::string name;

    if (!readInt("Enter Product ID: ", id))
        return;

    if (id <= 0)
    {
        std::cout << "Product ID must be positive.\n";
        return;
    }

    if (inventory.findItem(id) != nullptr)
    {
        std::cout << "Product ID " << id << " already exists. Choose 4 (Update Stock) to change its quantity.\n";
        return;
    }

    std::cout << "Enter Product Name: ";
    if (!std::getline(std::cin, name))
        return;

    if (name.find_first_not_of(" \t") == std::string::npos)
    {
        std::cout << "Product name cannot be empty.\n";
        return;
    }

    if (!readInt("Enter Quantity: ", quantity))
        return;

    if (!readDouble("Enter Price: $", price))
        return;

    if (quantity < 0 || price < 0)
    {
        std::cout << "Quantity and price cannot be negative.\n";
        return;
    }

    Item newItem(id, name, quantity, price);

    if (inventory.addItem(newItem))
    {
        hasUnsavedChanges = true;
        std::cout << "Product added successfully!\n";
    }
    else
        std::cout << "That Product ID already exists.\n";
}

void Application::viewProducts() const
{
    std::cout << "\n--- CURRENT INVENTORY ---\n";
    inventory.displayItems();
}

void Application::searchProduct() const
{
    int id;

    if (!readInt("Enter Product ID to search: ", id))
        return;

    if (id <= 0)
    {
        std::cout << "Product ID must be positive.\n";
        return;
    }

    const Item* item = inventory.findItem(id);
    if (item == nullptr)
    {
        std::cout << "Product not found.\n";
        return;
    }

    item->display();
}

void Application::searchProductsByName() const
{
    std::cout << "Enter part of a product name: ";
    std::string query;
    if (!std::getline(std::cin, query))
        return;

    const auto first = query.find_first_not_of(" \t");
    if (first == std::string::npos)
    {
        std::cout << "Enter at least one character to search by name.\n";
        return;
    }

    const auto last = query.find_last_not_of(" \t");
    const auto matches = inventory.findItemsByName(query.substr(first, last - first + 1));
    if (matches.empty())
    {
        std::cout << "No products matched that name.\n";
        return;
    }

    std::cout << "\n--- PRODUCT NAME SEARCH ---\nMatches: " << matches.size() << '\n';
    displayProducts(matches);
}

void Application::showLowStock() const
{
    int maximumQuantity;
    if (!readInt("Show products at or below this quantity (0 for out of stock): ", maximumQuantity))
        return;

    if (maximumQuantity < 0)
    {
        std::cout << "Enter a quantity of zero or more.\n";
        return;
    }

    std::cout << "\n--- LOW-STOCK REPORT ---\n";
    const auto matches = inventory.findLowStock(maximumQuantity);
    if (matches.empty())
    {
        std::cout << "No products have stock at or below " << maximumQuantity << ".\n";
        return;
    }

    std::cout << "Low-stock products: " << matches.size() << '\n';
    displayProducts(matches);
}

void Application::updateStock()
{
    int id;
    int quantity;

    if (!readInt("Enter Product ID (0 to go back): ", id) || id == 0)
        return;

    if (id < 0)
    {
        std::cout << "Product ID must be positive.\n";
        return;
    }

    const Item* item = inventory.findItem(id);
    if (item == nullptr)
    {
        std::cout << "Product ID " << id << " not found. Choose View Inventory to see available IDs.\n";
        return;
    }

    const int previousQuantity = item->getQuantity();
    std::cout << item->getName() << " (ID " << id << "), current stock: " << previousQuantity << ".\n";
    const std::string prompt = "Enter new total quantity for product " + std::to_string(id) + ": ";
    do
    {
        if (!readInt(prompt, quantity))
            return;

        if (quantity < 0)
            std::cout << "Enter a quantity of zero or more.\n";
    } while (quantity < 0);

    if (quantity == previousQuantity)
    {
        std::cout << "Product " << id << " quantity unchanged at " << previousQuantity << ".\n";
        return;
    }

    if (inventory.updateQuantity(id, quantity))
    {
        hasUnsavedChanges = true;
        std::cout << "Product " << id << " quantity updated from " << previousQuantity
            << " to " << quantity << ". Choose 5 (Exit) to save changes.\n";
    }
}

void Application::run()
{
    const std::string inventoryFile = "inventory.csv";
    std::error_code fileError;
    const bool hasSavedInventory = std::filesystem::exists(inventoryFile, fileError);

    if (fileError)
    {
        std::cout << "Could not check " << inventoryFile << ": " << fileError.message() << '\n';
        return;
    }

    std::string loadError;
    if (hasSavedInventory && !inventory.loadFromCsv(inventoryFile, loadError))
    {
        std::cout << "Could not load " << inventoryFile << ". " << loadError << '\n'
            << "Check the file before restarting.\n";
        return;
    }
    int choice;

    while (true)
    {
        showMenu();

        if (!readInt("Choose an option (1-7): ", choice))
        {
            if (hasUnsavedChanges)
            {
                std::cout << "\nWarning: Console input ended. Inventory changes were not saved.\n";
            }

            return;
        }
        switch (choice)
        {
        case 1:
            addProduct();
            break;

        case 2:
            viewProducts();
            break;

        case 3:
            searchProduct();
            break;

        case 4:
            updateStock();
            break;

        case 5:
            if (!inventory.saveToCsv(inventoryFile))
            {
                std::cout << "Could not save " << inventoryFile
                    << ". Changes are still in memory. Check that the folder is writable"
                    << " and the file is closed, then choose 5 (Exit) to retry.\n";
                break;
            }

            std::cout << "Inventory saved. Thank you for using NeverLack!\n";
            return;

        case 6:
            searchProductsByName();
            break;

        case 7:
            showLowStock();
            break;

        default:
            std::cout << "Invalid option. Choose a number from 1 to 7.\n";
            break;
        }
    }
}
