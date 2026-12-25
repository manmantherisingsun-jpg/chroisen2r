# Chro drops from monsters

Rolls an independent mod RNG after an enemy is killed. Overleveled enemies give nothing. Regular, named and boss enemies use 1, 6 and 10 chances out of 200.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Implementation

The manifest selects main.lua as the only implementation. The port reads this script when the game starts and supplies its events and filters.
