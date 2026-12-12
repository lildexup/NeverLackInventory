
#pragma once
#include "Inventory.h"

class Application
{
private:
    Inventory inventory;
    bool hasUnsavedChanges = false;
    void showMenu() const;
    void addProduct();
    void viewProducts() const;
    void searchProduct() const;
    void searchProductsByName() const;
    void showLowStock() const;
    void updateStock();

public:
    void run();
};
