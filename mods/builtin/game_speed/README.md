# Game speed

Speeds up normal field gameplay from 100% to 200%. Off by default.

Everything in the field speeds up together: player, enemies, cooldowns and effects. Menus, story events and fades keep their original speed. At 100%, or with the mod off, the original timing is untouched.

## Implementation

The mod answers one filter, `game_tick_period_ms`. The value is the time in milliseconds until the next game tick, after the game added its own delays. The extra arguments say where the player is: the game's menu number, the original speed option, the period before delays, the delay, and whether this is ordinary field play with no popup open. The mod only acts in ordinary field play and returns `round(period * 100 / percent)`, at least 1. Anything unexpected returns the original value.

Settings are in [mod.txt](mod.txt). `node --import tsx mods/builtin/game_speed/test.ts` checks the source and the manifest.
