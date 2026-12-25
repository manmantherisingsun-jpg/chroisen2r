# Autosave

Requests a save after map changes, level ups, quests, dungeon exits or an optional timer. A pending save waits for field control and a ten-second debounce. The original SAVE refusal rules apply.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Settings

```text
setting = interval choice 0 "Timer interval" "Used by Save on a timer." "5 minutes|10 minutes|15 minutes" binding=autosave_interval legacy=autosave_interval
```

```text
setting = map toggle on "Save on map change" "Save when you enter a new map." legacy=autosave_map
```

```text
setting = levelup toggle on "Save on level up" "Save when your character gains a level." legacy=autosave_levelup
```

```text
setting = quest toggle on "Save on quest complete" "Save when a quest is completed." legacy=autosave_quest
```

```text
setting = dungeon toggle on "Save after dungeon" "Save when you leave a dungeon." legacy=autosave_dungeon
```

```text
setting = timer toggle off "Save on a timer" "Save every few minutes. The interval is set in the Autosave settings." legacy=autosave_timer
```

```text
setting = notify toggle on "Show autosave message" "Show a short Autosaved message after each autosave." legacy=autosave_notify
```

## Implementation

Native code retains the frame-clock debounce and calls the engine SAVE command synchronously. It receives a public frame snapshot; it never reads or writes character-save bytes.
