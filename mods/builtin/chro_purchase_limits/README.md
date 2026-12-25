# Per-save purchase limits

Caps Chro shop rows 2:3, 2:8, 2:9 and 2:11 at 4, 10, 10 and 4 purchases. Counts persist per slot in moddata/chro_purchase_limits/.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Implementation

The manifest selects main.lua as the only implementation. The port reads this script when the game starts and supplies its events and filters.
