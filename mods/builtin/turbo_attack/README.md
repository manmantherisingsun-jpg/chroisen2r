# Turbo attack

Repeats held touch, keyboard or controller attacks at Slow, Normal or Fast cadence. The original press attacks once; repetition begins after one cadence interval. Losing field control clears the hold.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Settings

```text
setting = rate choice 1 "Attack rate" "How fast a held attack repeats." "Slow|Normal|Fast" binding=turbo_rate legacy=turbo_attack_rate
```

```text
setting = touch toggle on "Turbo on touch" "Repeat the on-screen attack button while it is held." legacy=turbo_touch
```

```text
setting = keyboard toggle on "Turbo on keyboard" "Repeat the A key while it is held." legacy=turbo_keyboard
```

```text
setting = controller toggle on "Turbo on controller" "Repeat the controller attack button while it is held." legacy=turbo_controller
```

## Implementation

Native code keeps per-frame hold and cadence bookkeeping off the Lua allocation path. The engine supplies input events and performs the original attack transaction.
