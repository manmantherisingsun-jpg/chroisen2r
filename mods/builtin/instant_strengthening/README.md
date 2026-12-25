# Instant strengthening

The original strengthening transaction and result tail still run. The roulette animation is skipped. The Protect Book choice is remembered separately.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Settings

```text
setting = protect_book_yes toggle off "Protect Book default" "No by default. Toggle to Yes for each new attempt." "No|Yes" legacy=protect_book_yes
```

## Implementation

The manifest selects main.lua as the only implementation. The port reads this script when the game starts and supplies its events and filters.
