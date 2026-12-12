# NeverLack Inventory Manager — Milestone 3

## Starting point

The C++ prototype already adds, lists, and looks up products, updates quantities, validates input, and saves and reloads inventory from CSV. The Milestone 2 notes and Week 3 commits show that bad input and resuming from a saved file took several rounds of testing. Milestone 3 focuses on two warehouse workflows that build on the original search and stock-view features. Milestone 4 reserves time for final reliability checks and release.

## Milestone 3 development plan

| Task | Target | Acceptance check |
| --- | --- | --- |
| Refactor product ID lookup | Start of Milestone 3 | Add, search, and update share the same lookup. Duplicate IDs and invalid quantities are still rejected. |
| Search products by name | First development pass | A partial name matches without regard to letter case. Multiple results display. Blank and unmatched searches have clear messages. |
| Report low stock | Second development pass | An entered maximum quantity includes products at or below that value. Zero reports out-of-stock products. Invalid input is rejected. |
| Build, test, and capture evidence | End of Milestone 3 | Verify both new workflows on several products, save and restart, and capture the build and console run in `images/`. |

## Milestone 4 development plan

| Planned GitHub issue | Target | Acceptance check |
| --- | --- | --- |
| Validate recovery from inventory file errors | First half of Milestone 4 | Use disposable data to check a damaged CSV and a failed write. Verify the existing file is preserved and a retry succeeds when the problem is fixed. |
| Verify and document the final release | End of Milestone 4 | Run the full workflow from a clean checkout, update setup instructions for the final menu, and attach final build and execution evidence. |
