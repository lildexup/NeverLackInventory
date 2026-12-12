> Use this worksheet to plan the next phase of your project **before you begin coding**

> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**

NeverLack Inventory Manager

**What does your program currently do? (1–3 sentences)**

My C++ console app tracks products by ID. I can add a product, view the inventory, search for one item, or update its quantity. The app saves inventory in a CSV file so I can pick up where I left off.

---
## 🔍 Current Progress Check

**What is working right now?**

I searched for product 101 and saw 20 gloves at $4.50. I changed the quantity to 25, exited, and searched for 101 after reopening the app. It still showed 25 at $4.50.

**What is NOT working or incomplete?**

I still need to check what happens when the saved file cannot be opened or contains a bad row. I also want to repeat the stock update with several products and check that only the selected product changes.

**What feels confusing or messy in your code?**

The part I want to make easier to follow is tracing one quantity from the keyboard, through the inventory update, into the CSV, and back onto the screen. An update can look right on screen even if the file write fails.

---
## 🚀 Feature Planning

List the features you plan to add or improve this week.

### Feature 1
**Name:**

More reliable stock updates

**What does this feature do?**

When someone picks Update Stock, I want the app to distinguish an unknown product ID from an invalid quantity. I will test zero, a negative number, and text. Zero is a valid count for an out-of-stock item.

**Why is this feature important?**

A worker should be able to record that the last pair of gloves is gone. A typo should leave the previous count intact and give the worker a clear way to try again.

---
### Feature 2
**Name:**

Clear feedback when saving or loading inventory

**What does this feature do?**

The normal save-and-reopen case works. Next I want the app to tell me if it cannot open an existing inventory file or save a change. I will test this using a disposable copy of the data.

**Why is this feature important?**

If the program says an update succeeded, I need to know I can close it and find the same count on the next shift.

---

### Feature 3 (optional)
**Name:**

Check saved records before loading them

**What does this feature do?**

I plan to check each row for a usable ID, name, quantity, and price. If a row is incomplete, the app should identify the line that needs attention and preserve the original file for correction.

**Why is this feature important?**

One incomplete row should be traceable. Silently dropping it and saving over the file could make a product disappear.

---
## 🧩 System Design Updates

**Will you need to create any new classes? If so, which ones?**

I can use the existing Item, Inventory, and Application classes for these changes.

**Will you modify any existing classes? How?**

Item holds the values for one product. I plan to keep the product lookup and quantity change in Inventory. Application can use the result to show a specific message and prompt the user again.

**What data structures will you use (vectors, 2D vectors, etc.)?**

The inventory uses a std::vector<Item>. I can search it by product ID and use a string to check one CSV row at a time as it loads.

---
## 🔄 Program Flow

**Describe how a user interacts with your program:**

1. Program starts → Load the saved inventory and show the numbered menu.
2. User chooses → Select 4 for Update Stock, enter product ID 101, and enter the new total quantity.
3. Program responds → Find the item, check the quantity, update it, and report whether the change was saved.
4. Loop/next step → Return to the menu. Select 5 to exit, reopen the app, then select 3 and search for 101 to verify the saved quantity.

---
## 🎯 Usability Improvements

How will you make your program easier to use this week?

- Clearer prompts:
  Show the product ID in the quantity prompt. Use wording such as “Enter the new total quantity for product 101” so it is clear whether to enter 25 or 5 when stock goes from 20 to 25.

- Better error handling:
  Give a specific message for an unknown ID, invalid quantity, or file error. For example, if someone types −1, explain that the quantity must be a whole number of zero or more.

- Improved menu/navigation:
  After an invalid quantity, let the user retry that field. After a successful update, show the product ID and new quantity, then display the main menu.

---
## ⚠️ Potential Challenges

**What do you think will be the hardest part this week?**

The hardest case is when a change works in memory but fails to save. I want the message on screen to match what will be available the next time the program opens.

**What is your plan if you get stuck?**

I will use a small test copy with two known IDs. I can set a breakpoint where the CSV is opened, inspect the file path, and compare the rows before and after one update.

---

## 📈 Level Up Goal

**What skill are you focusing on improving this week?**

I want to get better at debugging file input and output in C++.

**What will you do to improve it?**
(e.g., tutorial, practice, debugging, office hours)

I will write down the expected result before each test, run it in Visual Studio, then reopen the app to compare. I will include a blank inventory, two different IDs, and a file with a damaged row.

---
## 🗓️ Task Breakdown (GitHub Issues Planning)

List the tasks you plan to create as GitHub Issues:

- [ ] Test stock updates for zero, negative quantities, nonnumeric input, and an unknown ID.
- [ ] Report save and load failures with a message that identifies the file.
- [ ] Check CSV rows and report an incomplete record without overwriting the source file.
- [ ] Run a restart test with several products and compare each ID, quantity, and price.

---

## 🔥 Final Check

Before you start coding, ask yourself:

- [x] Do I know what I’m building this week?
- [x] Do I know where to start?
- [x] Did I break my work into small tasks?

If yes → start coding 🚀
If no → refine your plan first

---
## 😈 Final Thought

> Plan it now… or debug it later.
