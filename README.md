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
2. Open `dev/NeverLackInventoryApp/NeverLackInventoryApp.slnx` in Visual Studio with Desktop development with C++, the v145 toolset and the Windows SDK installed.
3. Choose **x64** and either **Debug** or **Release**. The project uses C++20.
4. Build the solution using Ctrl + Shift + B.
5. Run the program using Ctrl + F5.
6. Select an option from the console menu.

Choose **5 — Exit** to save inventory to `inventory.csv`. The app loads the file on startup when it exists. If console input ends before you save, the app preserves the last saved inventory and warns you if there are unsaved changes.

The application uses the current working folder for `inventory.csv`. Reopen from that folder to see saved records. Use a separate writable folder with a copy of the executable for tests. If a save fails, keep the application open, resolve the file error and choose 5 again.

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

### Week 4 release checks

Both x64 configurations passed 15 checks each. [Milestone 4 changes and test results](docs/Milestone4.md) include a failed-save test and the steps for retrying in the same session.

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

[Milestone 3 plan, implementation, and test evidence](docs/Milestone3.md)

[Changelog and test evidence](CHANGELOG.md)

## Week 3 Project Stand-Up

**Overview.** I worked on product search, stock updates, and how NeverLack handles unsaved inventory changes when console input ends.

**Improvements.** I added positive product ID validation and refactored Search Product to use `Inventory::findItem()`. I tested an existing ID, a missing ID, and a negative ID. I also checked that option 5 still saves.

**Challenges.** I used `hasUnsavedChanges` to track real inventory edits. When input ends after an edit, the app warns the user and leaves the saved CSV intact. With no edits, it exits quietly.

**Accomplishments.** Search Product uses the result from `Inventory::findItem()` to display the matching product or report a missing ID. The later name search and low-stock report build on that same separation between inventory data and the console. [Milestone 3 test results](docs/Milestone3.md#test-results)

**Feedback.** I haven’t received replies on my Week 3 post yet. I’d like a second look at whether the search messages clearly explain what went wrong.

**Next Steps.** Remove the unused `Inventory::searchItem()` method and rerun the search and save/reload checks.

## Week 4 Project Stand-Up

### NeverLack Inventory Manager — Final Project Stand-Up

⚙️ **Overview** — In Week 1, my goal was to test five situations in NeverLack. This week, both the Debug and Release builds passed 15 checks each, including a failed save and a restart.

🛠️ **Project wrap-up** — I finished three fixes with help from Codex. I removed the unused searchItem() method, moved the duplicate ID warning ahead of the product details, and fixed the message that said stock went from 8 to 8. Now the menu tells you the count stayed the same.

🌵 **Challenges** — What happens if I change the red tape count from 12 to 7, then enter 8 for blue tape when it already has 8? The program still needs to remember the change to red tape. Returning to the menu right away for blue tape keeps that earlier edit marked as unsaved.

📚 **Biggest takeaway** — I was surprised I could trace a stock update through all three classes. Application handles the menu, Inventory finds the product, and Item holds its quantity. Following that path helped me see where to check whether the count changed.

🔮 **Future development** — I want to get better at testing file errors. I’d add a repeatable test that blocks a save, checks the original file, then retries and verifies the new count after a restart.
