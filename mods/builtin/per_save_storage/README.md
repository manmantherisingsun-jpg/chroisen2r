# Per-save public storage

Uses exinven<slot>.dat instead of shared exinven.dat. The engine retains the first-copy and file recovery transaction.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Implementation

The manifest selects main.lua as the only implementation. The port reads this script when the game starts and supplies its events and filters.
