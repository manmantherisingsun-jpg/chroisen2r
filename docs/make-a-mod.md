# make a mod

ten minutes, one small file. you'll make everything in the Chro shop cost half, see it work, then change it into your own.

you need a port that builds. if `pnpm port:replay` ends with PASS, you're good. if not, start with [building.md](building.md).

## 1. copy the example

```sh
cp -r mods/examples/half_price_chro mods/builtin/
```

the folder has a `mod.txt` with the name and the default, a `main.lua` with the code, and a `README.md`. this is all of `main.lua`:

```lua
local mod = ...
mod.filter("shop_price", function(price, item_id)
  return (price + 1) // 2
end)
```

the game wants to know a price, your function gets the original one and gives back another.

## 2. tell the port it exists

mods are built into the port for now. open `port/mods/port-mods.c` and add `"half_price_chro"` to two lists: `supported` and `scriptMods`.

## 3. build and look

```sh
pnpm mods:check
pnpm port:build
out/port/release/chroisen2-port --apk inputs/original/chroisen2-1.0.6.apk --mod half_price_chro=1
```

load a save and open the Chro shop. the first tab sells Chro itself and stays the same, so look at the others: a Recovery Book costs 1 Chro instead of 2. `--mod half_price_chro=1` turns the mod on for this run; in the game it's a switch in the Mods menu.

## 4. make it yours

copy the folder again under your own name, with lowercase letters and underscores. use that same name for `id` in `mod.txt`, and add it to the same two lists. then try something:

- `mod.on("level_up", function() game.message("Nice!") end)` shows a message when you level up.
- `mod.random()` gives you luck without touching the game's own dice.
- a `setting = ` line in `mod.txt` gives your mod a slider or a switch in the menu.

[modding.md](modding.md) lists every event, filter and setting, and how to write a mod in C when Lua can't reach what you need.

## 5. share it

send a pull request. two rules: a new mod starts off, and it has no art, sound or text from the game in it. [CONTRIBUTING.md](../CONTRIBUTING.md) has the rest.
