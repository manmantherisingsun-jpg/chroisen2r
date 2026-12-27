# modding

start with [make a mod](make-a-mod.md) for a working example. [the built-ins](../mods/README.md) show what you can already change.

## where are my mods?

every build knows a fixed set of ids. dropping a new folder next to the game won't register it. add it to the source under `mods/builtin/<id>/` and rebuild. on Android, rebuild the app too.

- **Windows**. look for `mods\builtin` beside the executable.
- **Linux**. look beside the executable in `mods/builtin/`. packaged builds can use `../share/chroisen2r/mods/builtin/` relative to the executable.
- **Android**. the app copies `assets/exact/<id>/` from its own APK into private `files/builtin/<id>/` at startup. it doesn't load scripts from shared storage or imported saves.

on both desktop systems the launcher tries the folder beside the executable, then the share path, then `mods/builtin` in the working directory. `C2R_MODS_DIR` overrides the search. running the engine directly with `--apk` uses the working directory's `mods/builtin` unless you pass `--mods-dir DIR`. point it at the folder **containing** the mod folders.

## turn it on

open SYSTEM > Mods (F10 on PC). switch the mod on and restart the game. use the settings button on its row to change a value. a running mod sees the change the next time it reads that setting. choices go in `mods.dat` beside the saves.

with `--apk`, try `--mod price_cap=1 --mod price_cap.limit=2` for one run after building in the example. `--mod-store` takes the same assignments and saves them. `--no-mods` skips the loader entirely.

run from a terminal with `-v`. look for `mods:` lines with your id, settings and the handler count. Lua's `print` goes to standard output. errors go to standard error. on Android the game log is in private `files/logs/exact.log`. debugging is easiest on the desktop.

- missing id? check the working directory and both lists. `pnpm mods:check` checks packages under `mods/builtin`, not scripts in `examples`.
- `load` errors usually mean a missing file or bad Lua. `run` means the script failed at startup. either leaves it off. a callback error names the hook. a failed filter keeps the value it received.
- quiet hook? check spelling. unknown names can register without ever running. turn off other mods that use the same hook when testing.

## mod.txt

use [price_cap](../mods/examples/price_cap/mod.txt) as a template. give each mod a `README.md` too.

```text
id = price_cap
name = Price cap
description = Limit what an item can cost in Chro.
version = 1
author = chroisen2r
adapter = 2
default = off
order = 42
setting = limit slider 3 "Most Chro per item" min=1 max=10 step=1
script = main.lua
```

the first seven fields are required. match the folder name exactly. start ids and setting names with a lowercase letter, then use lowercase letters, digits or underscores. stay within 39 bytes for ids and 31 for setting names. put comments on their own lines starting with `#`.

- use `script = main.lua` for Lua or `native_builtin = mod.c` for C. the loader always looks for `main.lua` even if the checker accepts another filename.
- `order` sorts the menu and the manifest list in the tools. handlers run in registration order, C before Lua. the checker accepts `adapter` 1 and 2. use 2.
- `default_desktop = on` overrides `default` on PC and web. the engine uses `default` on Android and iOS. the checker also accepts `default_android`, `default_ios` and `default_web`. those don't override the engine.
- `requires = keyboard_shortcuts, controller_support` checks dependencies for missing ids and cycles. it won't turn them on. `network = required` is for the online placeholder. offline builds leave out its C source.
- `symbol` on a mod or setting is a unique uppercase C name for tools. leave it out for new mods.

### settings

```text
setting = sound toggle on "Sound" "Play a sound on pickup."
setting = look choice 0 "Look" "How it looks." "Plain|Fancy"
```

after `setting =` put a name, kind, default and quoted label. a quoted description is optional. choices start at 0. the desktop menu fits eight labels of up to 31 bytes each. put their labels last, separated by `|`. a slider needs nonnegative integer bounds and a positive step. the default must land on a step.

the built-ins also use `unit=`, `legacy=` and `binding=`. see [keyboard shortcuts](../mods/builtin/keyboard_shortcuts/mod.txt) for an `action` with default `-`. those buttons need menu code. adding a binding won't create a new Lua event.

the engine has room for 48 mods, 12 settings each and 128 handlers in total, including at most 64 Lua handlers. register handlers at startup.

## Lua

the script gets its own table as `...`. each script has its own Lua state. the snippets below show separate ideas. some change the game or write to a save. use a fresh saves directory and try one at a time. they share `local mod = ...`.

```lua
print(mod.id)                         -- folder name
mod.data.visits = 0                   -- memory for this run
print(mod.settings.limit)             -- read a setting
print(mod.setting("limit"))           -- always a number
print(mod.random())                   -- 0 inclusive to 1 exclusive
```

`mod.settings` gives a boolean whenever the maximum is 1, even for a choice with two labels. use `mod.setting` if you need the index. a missing setting reads as 0. the random sequence starts from the id each run and leaves the game's dice alone. only `chro_purchase_limits` gets its `mod.data` counts loaded and saved per slot.

### events

`mod.on` gets an event name and a function. the function gets a fresh table. these examples show every field Lua receives. changing it won't change the game.

```lua
mod.on("tick", function(e) print(e.frame) end)
mod.on("frame", function(e)
  print(e.now_ms, e.loaded, e.menu, e.popup, e.dungeon_active)
end)
mod.on("map_changed", function() game.message("New map") end)
mod.on("level_up", function() game.notice("Nice!", 2) end)
mod.on("quest_completed", function() print(game.add_chro(1)) end)
mod.on("quest_rewarded", function() print("Reward") end)
mod.on("shop_bought", function(e) print(e.item_id, e.tab, e.row) end)
mod.on("enemy_killed", function(e)
  print(e.enemy_id, e.level, e.x, e.y, e.boss, e.kind, e.player_level)
end)
mod.on("drop_tick", function() game.try_pickup(1) end)
```

- `tick` starts at 0. `frame` follows it. the clock is in milliseconds. menu 2 is the field. `loaded`, `popup` and `dungeon_active` are booleans. the first field sample sets the map and level to compare against.
- messages take short ASCII text (127 bytes). `notice` lets you pick a color. 2 is the usual save message color.
- `add_chro` accepts positive amounts during quest completion or an enemy kill. true means the request was accepted. the wallet write comes later and a quest can only pay once. kill events need Chro monster drops on. `enemy_id` and `kind` both carry the type. type 13 sets `boss` to true.
- `drop_tick` runs during drop processing. range 0 uses the usual reach, 1 uses 96 and 2 uses 160. only the built-in auto pickup gets its `tick` redirected here with a frame number.
- `if game.save() then game.message("Saved") end` tries a real save. use a spare slot. it returns false outside the field, in a dungeon or when saving is blocked.

the [other events](modding-c.md) also accept Lua listeners, but give them empty tables. for example, `mod.on("present", function() print("shown") end)` prints a line on each presentation. drawing needs C.

### filters

`mod.filter` gets a name and a function. the first argument is the current value, including earlier filters' changes. return an integer, true (1) or false (0). returning nil leaves it alone. only the first result counts.

```lua
mod.filter("shop_price", function(price, item_id) return (price + 1) // 2 end)
mod.filter("shop_can_buy", function(value, tab, row) return value end)
mod.filter("strengthen_animation", function(play) return 0 end)
mod.filter("strengthen_protection_default", function(yes) return 1 end)
mod.filter("hotbar_switch_animation", function(slide) return 0 end)
mod.filter("death_menu_rows", function(mask, books)
  if books == 0 then return mask & 13 end
end)
mod.filter("storage_file", function(mode, slot) return 1 end)
```

prices are in Chro. the buy check starts with the item icon id and only runs with Chro purchase limits on. its built-in filter returns a boolean, so later filters may already see 0 or 1. zero refuses the sale. the animation switches use 0 to skip. the protection prompt uses 1 for yes. clearing bit 1 hides the Recovery Book row. storage mode 1 selects a file per slot, 0 the shared file.

these hooks also take integers. the examples pass the current value through so you can log the arguments first.

```lua
mod.filter("game_tick_period_ms", function(ms, menu, speed, base, delay, field, panel) return ms end)
mod.filter("attack_repeat", function(path, frame) return path end)
mod.filter("input_shortcuts", function(enabled, controller) return enabled end)
mod.filter("input_device", function(enabled, device) return enabled end)
mod.filter("binding_prompt_mode", function(mode) return mode end)
mod.filter("hud_mask", function(mask, menu) return mask end)
mod.filter("camera_scale", function(percent, width, height, menu, option) return percent end)
mod.filter("options_write", function(write) return write end)
```

- the field timer accepts a positive period no longer than the original. speed runs from 0 to 6. the base plus signed delay gives the original period. field eligibility and the closed-panel flag are integers.
- attack repeat uses 0 for none, 1 for keyboard, 2 for controller and 3 for touch where supported. shortcuts asks about keyboard (0). device 0 means gamepad. nonzero enables either switch.
- prompt modes are 0 off, 1 touch, 2 controller and 3 keyboard. clearing the low bit of the HUD mask hides the directional pad.
- camera scale takes 1 to 10000 percent. stick close to the usual zoom to keep the picture in bounds. a nonzero write allows a pending camera option save.

## limits

Lua has base, table, string and math. there's no file access, package loader, OS or debug library. `load`, `loadfile`, `dofile` and `string.dump` are removed. scripts run on the game thread. an endless loop will hang it. only build code you trust.

use [C](modding-c.md) for drawing or input. keep private game structs and character save buffers out of mods. don't pack game files or replace the game's art or text. if you need another hook, add a general one in `port/mods/`. keep the original behaviour with mods off.
