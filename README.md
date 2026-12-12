# NeverLack Inventory Manager

## Project Overview
NeverLack Inventory Manager is a C++ console application designed to help manage warehouse inventory. The program allows users to add products, view current inventory, search for products, and update stock quantities.

This project was developed for COS119 at Full Sail University to practice object-oriented programming, C++ classes, functions, collections, and input validation.

## Features
- Add new warehouse products
- View all inventory items
- Search for products by ID
- Search for products by partial name
- Update product stock quantities
- Report products at or below a stock quantity
- Prevent duplicate product IDs
- Reject negative stock quantities
- Handle invalid menu selections
- Display an interactive console menu
- Save and reload inventory between sessions using `inventory.csv`
- Warn when console input ends with unsaved inventory changes

## C++ Classes

### Item
Stores individual product information:
- Product ID
- Product name
- Quantity
- Price

### Inventory
Manages warehouse products using a vector of Item objects.

Responsibilities:
- Add products
- Display inventory
- Search for products
- Update stock quantities

### Application
Controls the user interface and program execution.

Responsibilities:
- Display the main menu
- Process user selections
- Accept product information
- Connect the menu to inventory operations
- Handle invalid input

## Technologies Used
- C++
- Microsoft Visual Studio
- Git
- GitHub
- Object-Oriented Programming
- Standard Template Library (STL)

## How to Run
1. Clone the NeverLackInventory repository.
2. Open the Visual Studio solution in the dev/NeverLackInventoryApp folder.
3. Select the Debug and x64 configuration.
4. Build the solution using Ctrl + Shift + B.
5. Run the program using Ctrl + F5.
6. Select an option from the console menu.

Choose **5 — Exit** to save inventory to `inventory.csv`. The app loads the file on startup when it exists. If console input ends before you save, the app preserves the last saved inventory and warns you if there are unsaved changes.

## Application Menu
1. Add Product
2. View Inventory
3. Search Product
4. Update Stock
5. Exit
6. Search Products by Name
7. Low-Stock Report

For **6**, enter any part of the product name. The search ignores letter case. For **7**, enter the maximum quantity to show. Enter `0` to list out-of-stock products.

## Testing
The following functionality has been tested:

- Adding a warehouse product
- Displaying product details
- Searching for an existing product
- Updating stock quantities
- Rejecting duplicate product IDs
- Rejecting negative stock quantities
- Handling invalid menu options
- Exiting successfully without runtime errors

### Week 3 Checks

- **Search Product.** An existing ID displays the product details. An unknown positive ID such as `9999` displays “Product not found.” A negative ID such as `-1` displays “Product ID must be positive.”
- **Update Stock.** A negative product ID displays the validation message. Entering `0` returns to the menu without a stock change.
- **End of input.** At the Windows console menu, press Ctrl + Z, then Enter. The app exits quietly when there are no changes. After adding a product or changing its quantity, the app warns that the changes were not saved and preserves the existing CSV.
- **Save and reload.** Choose **5 — Exit** after an inventory change. Restart the app and search for the product to confirm the change was saved.

## Version Control
Development is tracked using Git and GitHub.

- main: Stable project branch
- dev: Active development branch

GitHub Issues and a Project board are used to organize development tasks and document completed features.

## Future Improvements
- Improve user input handling
- Expand warehouse inventory features

## Developer
Dexter Clark\
Full Sail University\
Computer Science


## Milestone 1 Stand-Up

### Overview

I built the foundation of NeverLack Inventory Manager, a C++ console application. The menu lets users add products, view inventory, search by product ID, and update stock quantities.

### Challenges

Input validation was a key part of the menu. I added checks for duplicate product IDs, negative stock quantities, and invalid menu choices, then tested those cases along with the normal inventory operations.

### Accomplishments

I split product data, inventory operations, and menu interaction into the `Item`, `Inventory`, and `Application` classes. The project built in Visual Studio, and I verified the basic operations from the console menu.

### Next Steps

I plan to test more edge cases in the inventory workflow and work toward saving inventory so it can be loaded the next time the program runs.

## Week 2 Project Stand-Up

**Overview.** I worked on numeric input validation, clearer stock-update feedback, and saving and loading inventory between sessions.

**Challenges.** A negative stock quantity and an unknown product ID used to show the same message. I also had to check that restarting the app loaded the updated quantity from the CSV.

**Accomplishments.** I added separate stock error messages and used the Day 3 exception-handling approach for whole numbers and prices. I verified that failed stock updates left product `101` at quantity `16`. After a valid update to `20` and a restart, the app found the product at quantity `20` and price `$4.50`.

**Next steps.** I plan to test the prototype with a larger inventory and improve how errors are presented when a saved file cannot be read.

[Milestone 2 prototype notes](docs/DClark_Milestone2.md)

[Milestone 2 planning worksheet](docs/DClark-Milestone2-Planning.md)

[Milestone 3 plan, implementation, and test evidence](docs/DClark_Milestone3.md)

[Changelog and test evidence](CHANGELOG.md)

## Week 3 Project Stand-Up

**Completed.** I added product ID validation to Search Product and Update Stock (#10), added an unsaved-changes warning when console input ends (#11), and refactored Search Product to call `Inventory::findItem()` directly (#12).

**Challenge.** The app needed to tell the difference between ending input after a real inventory change and ending input without changes. The `hasUnsavedChanges` flag records successful additions and stock updates that change the quantity.

**What I learned.** `Inventory::findItem()` returns a pointer to the matching product or `nullptr` when there is no match. `Application::searchProduct()` uses that result to decide what to show. I checked Search Product with an existing ID, an unknown positive ID, and a negative ID.

**Next steps.** I plan to review the changes on `dev`, check that the GitHub Project board is current, and prepare the Milestone 3 pull request into `main`.

## Milestone 3 Project Stand-Up

**Completed.** Added partial-name search and a low-stock report. Add Product, Search Product by ID, and Update Stock now use the same inventory lookup. [Issues #13–#16](https://github.com/lildexup/NeverLackInventory/issues?q=is%3Aissue+milestone%3A%22Milestone+3%22)

**Challenge.** Stock reports needed to use the latest quantity, including changes made before saving. The test moved Packing Tape from 3 to 12, verified that it dropped off the report at a maximum of 3, then saved and restarted to verify the new count.

**Validation.** The Debug x64 build finished with zero warnings and errors. All 23 console checks passed. [Build and console evidence](docs/DClark_Milestone3.md#screenshots)

**Next steps.** Test recovery after a failed save and verify the release from a clean checkout. [Issue #17](https://github.com/lildexup/NeverLackInventory/issues/17) · [Issue #18](https://github.com/lildexup/NeverLackInventory/issues/18)
