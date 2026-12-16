# Changelog

## Milestone 4 | Inventory validation and recovery

- Reject a repeated product ID before collecting the name, quantity and price. The warning directs the user to Update Stock.
- Report an unchanged quantity without rewriting the item or clearing earlier pending edits.
- Remove the unused search method and keep ID lookup in `Inventory::findItem()`.
- Verify both x64 configurations with disposable inventory data. [Test results and recovery steps](docs/Milestone4.md)

## Milestone 3 — Inventory Search and Reporting

- Added partial product name search with case-insensitive matching and support for multiple results.
- Added a low-stock report that includes quantities at or below the entered maximum. A maximum of zero shows out-of-stock items.
- Reused the same product ID lookup across inventory additions, searches, and stock updates.
- Rebuilt with Visual Studio MSBuild in Debug x64 and passed all 28 console checks, including processed-character validation and save and restart. [Milestone 3 test results and screenshots](docs/Milestone3.md#test-results)

## Milestone 2 — Improved Usability

### Stock updates

- Show the product name, ID, and current stock before asking for the new total. Entering zero for a quantity records an out-of-stock product.
- Check the product ID first and point users to View Inventory if the ID is missing. At the product ID prompt, zero returns to the main menu.
- Retry invalid quantities in place. After a successful update, show the old and new totals and explain how to save on exit.

### Inventory files

- Report the line number for an invalid CSV record or duplicate ID so users can find the problem. A file with invalid data stays untouched.
- Explain how to retry a failed save. Changes stay in memory while the user fixes the problem.

### Verification

Built with GNU C++20 and ran seven functional checks. The [build and test output](images/milestone2-testing.png) shows the cases covered. The [console run](images/milestone2-run.png) shows invalid quantity retries and two products after a restart.
