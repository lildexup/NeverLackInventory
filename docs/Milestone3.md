# NeverLack Inventory Manager — Milestone 3

## Starting point

The C++ prototype already adds, lists, and looks up products, updates quantities, validates input, and saves and reloads inventory from CSV. The Milestone 2 notes and Week 3 commits show that bad input and resuming from a saved file took several rounds of testing. Milestone 3 focuses on two warehouse workflows that build on the original search and stock-view features. Milestone 4 reserves time for final reliability checks and release.

## Milestone 3 development plan

| Task | Target | Acceptance check |
| --- | --- | --- |
| [#13](https://github.com/lildexup/NeverLackInventory/issues/13) Refactor product ID lookup | Start of Milestone 3 | Add, search, and update share the same lookup. Duplicate IDs and invalid quantities are still rejected. |
| [#14](https://github.com/lildexup/NeverLackInventory/issues/14) Search products by name | First development pass | A partial name matches without regard to letter case. Multiple results display. Blank and unmatched searches have clear messages. |
| [#15](https://github.com/lildexup/NeverLackInventory/issues/15) Report low stock | Second development pass | An entered maximum quantity includes products at or below that value. Zero reports out-of-stock products. Invalid input is rejected. |
| [#16](https://github.com/lildexup/NeverLackInventory/issues/16) Verify inventory reports and CSV persistence | End of Milestone 3 | Verify both workflows on several products, exercise input rejection, then save and restart to verify the updated data. |

## Milestone 4 development plan

| Planned GitHub issue | Target | Acceptance check |
| --- | --- | --- |
| [#17](https://github.com/lildexup/NeverLackInventory/issues/17) Validate recovery from inventory file errors | First half of Milestone 4 | Use disposable data to check a damaged CSV and a failed write. Verify the existing file is preserved and a retry succeeds when the problem is fixed. |
| [#18](https://github.com/lildexup/NeverLackInventory/issues/18) Verify and document the final release | End of Milestone 4 | Run the full workflow from a clean checkout, update setup instructions for the final menu, and attach final build and execution evidence. |

## What changed

- **Product name search.** Option 6 accepts part of a name, ignores letter case, and shows every matching product. It reports blank searches and searches with no match.
- **Low-stock report.** Option 7 lists products at or below the entered maximum. Enter `0` to see out-of-stock products. The report reflects stock updates as soon as they happen.
- **Code organization.** `Inventory` reuses one product ID lookup for adding, finding, and updating products. `Application` reads the user’s request and asks `Inventory` for a vector of matching `Item` records. `Item` displays the details for each result. The refactor, name search, and stock report each have their own commit.

## Input validation

`Application` reads a whole line, then passes a `consumed` counter to `std::stoi` or `std::stod` inside a `try` block. In `2abc`, the integer conversion consumes only `2`, and the remaining characters cause the prompt to reject it. The same check rejects decimals at integer prompts and text after a price. Trailing whitespace is allowed. The catch blocks handle missing numbers and numbers outside the supported range, and the prompts read a new line for a retry.

The new low-stock option uses the existing integer reader and checks that the threshold is zero or higher. Zero represents items that are out of stock. Positive product IDs and menu ranges are checked separately from number conversion so a valid number still has to make sense for the operation.

## Test results

The Visual Studio MSBuild Debug x64 rebuild completed with **0 warnings and 0 errors**. **All 28 console checks passed** using disposable CSV data, including five follow-up checks for processed characters, range limits, and retry behavior.

| Check | Result |
| --- | --- |
| Name search | `gLoVeS` matched both Safety Gloves and Cut-Resistant GLOVES. Blank and unmatched input returned clear messages. |
| Low stock | A maximum of 3 included products with quantities 0 and 3. A maximum of 0 returned only the out-of-stock product. Negative and nonnumeric inputs were rejected. |
| Update and restart | Packing Tape moved from 3 to 12, dropped out of the report at threshold 3, and loaded at 12 after saving and restarting. |
| Existing data | Duplicate and invalid IDs were rejected. Quoted product names survived a reload. Ending input before saving kept the previous quantity. |
| Processed characters and retry | The program rejected letters, `2abc`, `abc5`, symbols, integer-field decimals, overflow, out-of-range menu choices, and invalid prices. A valid add, search, and save worked after repeated invalid entries. |

## Screenshots

- [milestone3-run.png](../images/milestone3-run.png) shows the compiler result and an inventory lookup after restart.
- [milestone3-features.png](../images/milestone3-features.png) shows name search, low-stock results, and the out-of-stock report.
