# modding

a mod is a folder in `mods/builtin/`. the port loads it when the game starts. the game code never knows a mod exists: the port stops at certain moments, called hooks, and asks each enabled mod.

today a mod has to be built into the port. there's no folder where players can drop one in yet, and mods can't replace the game's text or art files.

## what's in a mod

```text
mods/builtin/<id>/
  mod.txt      name, description, default and settings
  main.lua     a Lua script, or
  mod.c        a C file
  README.md    what it does
```

`<id>` is lowercase with underscores, and the same as `id` in `mod.txt`. a mod is Lua or C, not both. use Lua for rules (prices, drops, pickups) and C for drawing and input.

never made one? [make-a-mod.md](make-a-mod.md) goes from nothing to a working Lua mod in five steps. this page is the full list.

## trying a mod

`--mod <id>=1` turns a mod on for one run, and `--mod <id>.<setting>=<value>` changes a setting. in the game, use the Mods menu; it saves your choices in `mods.dat` next to your saves.

## a C mod

`mods/examples/map_notice/` counts the maps you enter and shows a message. copy the folder to `mods/builtin/`, then in `port/mods/port-mods.c` add `X(map_notice)` to `NATIVES` and `"map_notice"` to `supported`. a C file starts by defining `C2R_BUILTIN_ID` as its own id.

C mods include only `mods/api/chroisen2r_mod.h` and their own headers. they never touch the game's structs directly. start with that header: it has every struct and function a mod can use.

## mod.txt

```text
id = half_price_chro
name = Half-price Chro shop
description = Everything in the Chro shop costs half.
version = 1
author = you
adapter = 2
default = off
order = 40
script = main.lua
```

- `script` or `native_builtin` names the file to run.
- `default_desktop` overrides `default` on PC and on the web. Android and iOS use `default`. the checker also accepts `default_android`, `default_ios` and `default_web`, but the port doesn't read them yet.
- `setting` adds an option to the menu:

```text
setting = range slider 100 "Range" min=50 max=200 step=10
setting = sound toggle on "Sound" "Play a sound on pickup."
setting = look choice 0 "Look" "How it looks." "Plain|Fancy"
```

the built-in mods also carry `symbol`, `adapter` and, on settings, `binding=`, `legacy=` and `unit=`. the checker wants `adapter = 2` for a mod with code. the port reads none of them, so leave the others out of your own mod.

## Lua

the script gets its mod table as `...`:

```lua
local mod = ...
mod.on("level_up", function() game.message("Nice!") end)
mod.filter("shop_price", function(price, item_id) return price end)
```

- `mod.on(event, fn)` runs when something happened.
- `mod.filter(name, fn)` gets the original value and returns the one to use.
- `mod.settings.<name>` reads a setting. toggles are true or false, choices count from 0.
- `mod.random()` gives a number from 0 to 1 without touching the game's own random numbers.
- `game.message(text)`, `game.notice(text, color)`, `game.try_pickup(range)` and `game.save()` do things in the game. `game.add_chro(n)` works while `enemy_killed` or `quest_completed` is running.

an error in a script is printed to the terminal and the original value is kept. there's no file access.

| event                                       | what you get                                                                                                             |
| ------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------ |
| `tick`                                      | `frame`                                                                                                                  |
| `frame`                                     | `now_ms`, `loaded`, `menu`, `popup`, `dungeon_active`                                                                    |
| `map_changed`, `level_up`, `quest_rewarded` | nothing extra                                                                                                            |
| `quest_completed`                           | nothing extra in Lua yet. C mods get `side`, `id` and `first_time`                                                       |
| `shop_bought`                               | `item_id`, `tab`, `row`                                                                                                  |
| `enemy_killed`                              | `enemy_id`, `level`, `x`, `y`, `boss`, `kind`, `player_level`. only sent while the built-in Chro monster drops mod is on |

| filter                          | the value, then extra arguments                                                                                   |
| ------------------------------- | ----------------------------------------------------------------------------------------------------------------- |
| `shop_price`                    | the price, then the item id                                                                                       |
| `shop_can_buy`                  | the item id, then tab and row. return true or false. only asked while the built-in Chro purchase limits mod is on |
| `strengthen_animation`          | 1 to play it, 0 to skip it                                                                                        |
| `strengthen_protection_default` | which answer starts selected                                                                                      |
| `hotbar_switch_animation`       | 1 to slide the hotbar to the next page, 0 to switch right away                                                    |
| `death_menu_rows`               | which rows show, then the number of Recovery Books                                                                |
| `storage_file`                  | 0 for shared storage or 1 for one per save, then the slot                                                         |

C mods get the same events and filters, and more for drawing, input, the camera and the merchant. `port/mods/` is where they're sent from.

## house rules

- new mods start off. with every mod off, the game behaves like the original.
- keep a mod's data out of the character saves.
- if a hook you need doesn't exist, add a general one to `port/mods/`, not one that knows your mod's name.
- no art, sound or text from your APK in a mod.
