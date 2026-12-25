# Controller & Keyboard UI

Shows which key or button does what, and lays out the skills for keyboard and controller. On by default on PC.

The display follows what you used last: a key press, a controller, or a finger. Mouse clicks don't change it. Touch brings back the original layout right away.

With keyboard or controller, the movement pad is hidden and the five skill slots read 1 to 5 from left to right, with attack on their right. Everything else stays where it was. Small hints show the real binding, also after you rebind it. Xbox, PlayStation and Nintendo controllers get their own symbols. A line under a hint means hold. Menus show Confirm and Back at the bottom right.

## Settings

- `mode`: auto, touch, controller or keyboard.
- `glyphs`: auto, xbox, playstation or nintendo.
- `show_menu_prompts`: show Confirm and Back in menus.

## Implementation

The mod changes the picture, never the input. It draws with the original art and tells the port where it moved the buttons, so a click still hits what you see. No option file or save is changed.
