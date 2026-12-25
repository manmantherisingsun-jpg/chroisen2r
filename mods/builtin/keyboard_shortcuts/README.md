# Keyboard shortcuts

Enables host shortcuts and rebinding while retaining original navigation keys when disabled. Controller-generated navigation is accepted independently.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

L is **Details / map labels / skip scene**. Rebinding that action also moves
story Skip. Escape pauses story scenes; Tab remains the menu binding.

## Settings

```text
setting = rebind action - "Rebind controls" "Change keyboard shortcuts." binding=keyboard legacy=keyboard_rebind
```

## Implementation

Native code registers the action schema and shortcut acceptance filters before host input initialization. SDL conversion, binding-file IO and action dispatch remain host services.
