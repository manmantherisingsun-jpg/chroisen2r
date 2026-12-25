# Quick hotbar

The page button (or backtick, or LB on a controller) switches the five hotbar buttons at once, and the skills and items on the new page work right away. Off by default, no settings.

In the original the buttons slide to the page button and back first. That takes 9 frames, over half a second at normal speed, and until it is done no skill on the bar works. Nothing else changes: cooldowns, MP and what sits in each slot are the same.

## Implementation

[main.lua](main.lua) answers one question, the `hotbar_switch_animation` filter, with "no". The port then ends the slide itself, on the page the original would end on, so a save made right after a switch holds that page too. That part is `port_game_hotbar` in `port/mods/game.c`; it runs after every input and every frame, and the game code in `decomp/` isn't touched.
