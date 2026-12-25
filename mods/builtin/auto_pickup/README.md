# Auto pickup

Attempts one live drop every six field frames. Normal range uses the original 25-pixel pickup box; Wide and Very wide use 96- and 160-pixel radii. Inventory refusal and messages use the original pickup transaction.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Settings

```text
setting = range choice 0 "Pickup range" "How far around you drops are collected." "Normal|Wide|Very wide" binding=pickup_range legacy=auto_pickup_range
```

## Implementation

The manifest selects main.lua as the only implementation. The port reads this script when the game starts and supplies its events and filters.
