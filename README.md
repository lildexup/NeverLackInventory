# NeverLack Inventory Manager

## Project Overview
NeverLack Inventory Manager is a C++ console application designed to help manage warehouse inventory. The program allows users to add products, view current inventory, search for products, and update stock quantities.

This project was developed for COS119 at Full Sail University to practice object-oriented programming, C++ classes, functions, collections, and input validation.

## Features
- Add new warehouse products
- View all inventory items
- Search for products by ID
- Update product stock quantities
- Prevent duplicate product IDs
- Reject negative stock quantities
- Handle invalid menu selections
- Display an interactive console menu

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

## Application Menu
1. Add Product
2. View Inventory
3. Search Product
4. Update Stock
5. Exit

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

## Version Control
Development is tracked using Git and GitHub.

- main: Stable project branch
- dev: Active development branch

GitHub Issues and a Project board are used to organize development tasks and document completed features.

## Future Improvements
- Save inventory data to files
- Load inventory data when the application starts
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

[Changelog and test evidence](CHANGELOG.md)
