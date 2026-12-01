# NeverLackInventory
C++ Warehouse Inventory Management System 


## Week 2 Project Stand-Up

**Overview.** I worked on numeric input validation, clearer stock-update feedback, and saving and loading inventory between sessions.

**Challenges.** A negative stock quantity and an unknown product ID used to show the same message. I also had to check that restarting the app loaded the updated quantity from the CSV.

**Accomplishments.** I added separate stock error messages and used the Day 3 exception-handling approach for whole numbers and prices. I verified that failed stock updates left product `101` at quantity `16`. After a valid update to `20` and a restart, the app found the product at quantity `20` and price `$4.50`.

**Next steps.** I plan to test the prototype with a larger inventory and improve how errors are presented when a saved file cannot be read.

[Milestone 2 prototype notes](docs/DClark_Milestone2.md)
