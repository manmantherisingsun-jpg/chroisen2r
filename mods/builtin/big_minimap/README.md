# Bigger dungeon minimap

Enlarges the dungeon room-grid preview with nearest-neighbor scaling. Status, movement and right-side action controls remain clear; tapping the preview still uses the original MAP action.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Settings

```text
setting = percent slider 200 "Size" min=150 max=250 step=50 unit=% binding=minimap legacy=big_minimap_percent
```

## Implementation

Native code scales the rendered minimap pixel buffer and calculates its hit rectangle. The engine exposes only a public image and generic layer-render command.
