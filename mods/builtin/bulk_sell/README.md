# Bulk sell

Sell many items at once on the original merchant screen. Off by default.

## How to use it

Hold an item for half a second, or tap Select next to your gold. Then tap items to mark them, on any bag tab. The button shows how many you marked and what you'll get. Tap Sell and confirm; No is selected first. Cancel or Back clears your marks.

- Items that stack are sold as whole stacks.
- Equipped gear, locked slots and items the merchant doesn't take can't be marked. The screen says why.
- The final question counts your valuable items (strengthened, enchanted, set or high grade).

## Settings

**Protect quest items** is on by default. It keeps the number of items your active quests need, and Ralph's Helmet until its quest is over. If selling a whole stack would leave too few, that stack can't be marked. Single sales and discarding work like the original, so this only protects you here.

## Implementation

The mod draws the selection and asks. The port owns prices, checks and the sale itself: it gives the mod a quote, checks everything again when you confirm, and removes either all marked items or none. Prices follow the original rule. If your bag changes in between, the marks are cleared.

`node --import tsx mods/builtin/bulk_sell/test.ts` checks the source; with `--run` it also compiles the mod and tests it.
