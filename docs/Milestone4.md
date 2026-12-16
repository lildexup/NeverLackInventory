# NeverLack Inventory Manager | Milestone 4

A stock count should change only when the user enters a different number. The last saved inventory should survive an unsuccessful save. These two cases guided the final changes and tests.

## Changes to the console

| GitHub issue | Change | How to check it |
| --- | --- | --- |
| [#20](https://github.com/lildexup/NeverLackInventory/issues/20) | Removed the unused `Inventory::searchItem()` declaration and definition after instructor feedback. The menu already uses `findItem()`. | Option 3 displays a known ID and handles a missing ID. Option 6 still returns both matches for `tApE`. |
| [#21](https://github.com/lildexup/NeverLackInventory/issues/21) | Check for an existing product immediately after validating the ID. If the ID exists, tell the user where to update stock. Keep the second check in `Inventory::addItem()` for callers such as CSV loading. | Try to add 101 twice. The second attempt returns to the menu before asking for a name, quantity or price. The original record stays intact. |
| [#22](https://github.com/lildexup/NeverLackInventory/issues/22) | Return early when the total is unchanged. This prevents a misleading update message and leaves the previous unsaved state alone. | Enter 8 for an item with 8 units. The menu confirms that the count is unchanged. Try this after editing a different item and verify the earlier change still saves. |

## How the classes work together

`Application` reads the ID and asks `Inventory` for a `const Item*`. A null pointer means there is no matching product. The menu checks the pointer before using it to read the current quantity. The vector in `Inventory` owns the items. The menu uses the pointer only for this lookup and never deletes it.

When the quantity changes, `Inventory::updateQuantity()` calls `Item::setQuantity()`. A successful change sets `hasUnsavedChanges` to true. A second request that leaves an item unchanged must preserve that flag because another product may still have unsaved edits.

## File recovery and instructor feedback

[Issue #17](https://github.com/lildexup/NeverLackInventory/issues/17) covers damaged files and failed saves. The checks used disposable working folders and compared the saved file before and after each failure. The existing recovery logic passed these tests.

1. Save product 101, Blue Tape, with 8 units at $4.50. In the test folder create a directory named `inventory.csv.tmp`. This prevents the application from creating its temporary file.
2. Restart, choose 4 and change the count to 2. Choose 5. The save error explains that the change is still in memory and that option 5 retries the save. The saved CSV still contained 8 units and matched the previous file byte for byte.
3. Rename the blocking directory while NeverLack is still running. Choose 5 again. The save succeeded. After relaunching, option 3 showed 2 units for ID 101.
4. Separately, start with a damaged header, then test a file containing a duplicate product ID. In each case the program reported the problem and left the file unchanged.

These checks cover a failed temporary write and an in-session retry. An unsaved edit is still at risk if the process is closed before the retry succeeds.

## Release verification

On December 16, 2026, a clean checkout of [the tested C++ revision](https://github.com/lildexup/NeverLackInventory/tree/7b52f45) built in Visual Studio MSBuild with the v145 toolset and C++20. Both x64 configurations produced **0 errors and 0 warnings**. Codex assisted with the code changes and ran 15 scripted console checks per configuration.

| Test group | Cases | Debug x64 | Release x64 |
| --- | ---: | --- | --- |
| Empty inventory, invalid menu input, adding products, saving and reopening | 2 | Pass | Pass |
| Known, missing and invalid IDs, partial names and the low-stock boundary | 3 | Pass | Pass |
| Duplicate ID at the menu, invalid and fresh IDs, and duplicate records in CSV | 3 | Pass | Pass |
| Unchanged positive and zero totals, an earlier pending edit, cancellation and missing IDs, negative input followed by a valid update | 5 | Pass | Pass |
| Damaged header and blocked save followed by retry | 2 | Pass | Pass |

An additional two-product check changed Red Tape from 12 to 7 and then left Blue Tape at 8. Saving and reopening preserved both values. The original menu and data format remain compatible with Milestone 3.

## Captured output

[Release rebuild](../images/final-build.png) · [Product search and low stock](../images/final-features.png) · [Validation, saving and restart](../images/final-run.png)

These images render the MSBuild log and selected console output from the tested executable. Inputs were sent to the running program at its prompts. The two panels in each console image show related steps from the same test.

## Final verification screenshots

See the [successful Release build](../images/release-build.jpeg) and the [search and low-stock demonstration](../images/release-run.jpeg) for revision `072b60d`. These screenshots show the MSBuild and console output in a browser. Only documentation and evidence changed after the tested C++ revision.
