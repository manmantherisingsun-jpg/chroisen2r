# make a mod

let's cut the price of a Recovery Book from 2 Chro to 1. all you need is a working build and a few lines of Lua.

start with [building.md](building.md). run these commands from the repo root on Linux. we'll use the 64-bit build. if you built for 32 bits, leave out `--arch x86_64` and use `release` in place of `x86_64-release`.

## 1. copy the example

```sh
cp -r mods/examples/half_price_chro mods/builtin/
```

open `main.lua` in your new copy. here's the whole filter.

```lua
local mod = ...
mod.filter("shop_price", function(price, item_id)
  return (price + 1) // 2
end)
```

the shop calls this when it loads an item. `//` rounds down, so we add one first. a price of 3 becomes 2. the first tab sells Chro itself and stays the same.

## 2. register it

in [port/mods/port-mods.c](../port/mods/port-mods.c), find the line starting with `static const char *const supported[]`. put `"half_price_chro",` just after the opening brace. do the same in `scriptMods[]`. keep the quotes and the comma.

```sh
pnpm mods:check
pnpm port:build --arch x86_64
```

rebuild when you change the lists or C code. you can edit the copy of `main.lua` in `mods/builtin/` and just start the program again.

## 3. try it

```sh
game=out/port/x86_64-release/chroisen2-port
apk=inputs/original/chroisen2-1.0.6.apk
trial=$(mktemp -d)
"$game" --apk "$apk" --saves "$trial/saves" --mod half_price_chro=1 -v
```

this gives you fresh saves. start a game, walk out of the house and finish the town scene. open the Chro shop and look at the second tab. the Recovery Book should cost 1. change `=1` to `=0` and try again to see the old price.

### without a window

skip the last command above. keep the variables and run this in the same terminal. it plays through to town and opens the second tab.

```sh
cat port/mods/replays/mods-field.txt mods/examples/shop.txt > "$trial/shop.txt"
"$game" --apk "$apk" --saves "$trial/on" --out "$trial/shots" \
  --script "$trial/shop.txt" --mod half_price_chro=1 -v
```

open `$trial/shots/books.png` to see the price. look for `mods: half_price_chro on` in the terminal. to see the actual numbers, add `print(item_id, price, (price + 1) // 2)` just above the return in the built-in copy. rerun with a fresh saves folder. the first row should read `869  2  1`.

## 4. change it

```sh
cp -r mods/examples/price_cap mods/examples/map_log mods/builtin/
```

put `"price_cap", "map_log",` at the start of the same two lists. run the two commands from step 2 again.

- [price_cap](../mods/examples/price_cap/) adds a slider in `mod.txt`. its filter reads `mod.settings.limit`. cheaper items keep their price.
- [map_log](../mods/examples/map_log/) listens for a change of map. it counts changes in memory and prints the count. the first map doesn't count.

```sh
"$game" --apk "$apk" --saves "$trial/cap" --out "$trial/capped" \
  --script "$trial/shop.txt" --mod price_cap=1 --mod price_cap.limit=1 --mod map_log=1 -v
```

look for `map_log` and a count, then `price_cap` lines with the item id, old price and new price. try a limit of 3 in a fresh saves folder. a price of 2 should now stay 2.

## 5. share it

pick a new folder name and use it for `id` and both registrations. keep `default = off`. include your README and the changes to the lists in a pull request. say how to try it and what changes with it off. leave out the APK, saves and anything copied from the game, even text. see [contributing](../CONTRIBUTING.md) for the checks and license.

[modding.md](modding.md) covers the menu, errors and the hooks you can use.
