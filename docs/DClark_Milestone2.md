# NeverLack Inventory Manager — Milestone 2

## Prototype changes

NeverLack saves inventory to `inventory.csv` when the user chooses Exit. It loads that file on startup, so product IDs, names, quantities, and prices carry over between sessions. On the first run, the app starts with an empty inventory.

## Code structure and usability

`Inventory` reads and writes the CSV. `Application` decides when to load and save and reports file errors. The loader checks each row before replacing the in-memory inventory. If an existing CSV cannot be loaded, startup stops to protect the file from being overwritten.

The application uses the Day 3 `try`/`catch` approach for whole-number and price input. Stock updates now report a negative quantity and a missing product ID separately, so the user knows which input to correct.

## Testing

- Tried letters, symbols, mixed text and numbers, and out-of-range values at the numeric prompts. The app rejected the invalid input and accepted valid entries.
- Added Safety Gloves as product `101` with quantity `16` and price `$4.50`. A negative quantity and an unknown product ID produced different messages and left the quantity at `16`. A valid update to zero also worked.
- Updated product `101` to quantity `20`, chose Exit to save, restarted, and searched for the product. The result showed quantity `20` and price `$4.50`.
