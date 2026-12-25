# Free Chro shop

Replaces Chro item prices with zero. Purchase validation and delivery remain engine transactions.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Implementation

The manifest selects main.lua as the only implementation. The port reads this script when the game starts and supplies its events and filters.
