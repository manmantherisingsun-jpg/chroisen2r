# contributing

you don't have to know C to help. pick what fits:

- **you played it and something was off.** open an issue with the steps. that's worth a lot, because the byte check can't see the port or the mods.
- **you read some code and got what it does.** give a function, a struct member or a number a better name, or say so in an issue.
- **you miss something in the game.** [make a mod](docs/make-a-mod.md), or write the idea down for someone else.
- **you like puzzles.** six functions have the right bytes but not yet nice source. they're listed under `codeRules` in `decomp/status.json`.

## the basics

keep changes small and say what they fix. for a bug, include the steps to reproduce it and how you checked the fix. never include APKs, game art or sound, saves or signing keys, not even in an issue.

nobody pushes to `main` directly. make a fork or a branch, open a pull request, and it goes in once it's been looked at. one thing per pull request is easiest to say yes to.

by sending a change to `port/`, `mods/`, `tools/` or `docs/` you agree to share it under the [MIT license](LICENSE).

## before you send it

```sh
pnpm install
pnpm test
pnpm typecheck
pnpm lint
```

if you touched `port/` or `mods/`, also run `pnpm port:build && pnpm port:replay`. it has to end with PASS. [docs/building.md](docs/building.md) lists what you need.

## fixing the port

host code lives in `port/`. one statement per line, normal indentation, comments that explain why. if the original game does something odd, the port keeps it; fixes to the game's own behaviour belong in a mod.

## cleaning up the decomp

every change under `decomp/` has to compile to the exact same bytes.

1. run `pnpm decomp:setup --apk FILE` once, then `pnpm decomp:verify` before you change anything. it should say PASS.
2. make your change. better names, real types, comments and structs are all welcome. function and global names that come from the original library (they're in `decomp/catalog.json`) keep their spelling.
3. `pnpm decomp:score` is the fast loop. it only recompiles what changed and writes `out/decomp/scoreboard.md`. a function that stopped being exact shows up as `near`.
4. run `pnpm decomp:verify` again. it has to end with PASS.
5. if a function moved between "nice" and "not yet", run `pnpm docs:art` so the map in the README is right.

don't add fake code to force a match: no `volatile` tricks, dummy locals, empty blocks, offset casts or inline assembly. a flag for one file in `decomp/config.json` is only fine if every function of that original module stays exact with it. headers in `decomp/include/` are shared, so a change there touches many files.

six functions match the bytes but still break one of these rules. one of them is `FrameGoEntitys`, the only function whose C doesn't produce the original bytes yet.

quoted includes in `decomp/` are relative to the file. leave `decomp/libgcc/` and `decomp/module-28/zlib/` alone: that's upstream code with its own license.

## writing a mod

[docs/make-a-mod.md](docs/make-a-mod.md) walks through your first one and [docs/modding.md](docs/modding.md) has the full list. new mods start off, and with them off the game has to behave like the original. run `pnpm mods:check` after changing a package.
