# Upscaling

Filters the finished picture before it goes to the screen. Off by default. It doesn't change the game's art, the camera or your saves.

## Settings

- **Sharp**: enlarges the pixels by a whole number (up to 4x), then fits the rest smoothly. At an exact whole-number size it looks the same as no filter.
- **Scale2x** and **Scale3x**: smooth diagonal edges with fixed rules. Flat colours don't change.
- **Scale2x smooth**: Scale2x, then a smooth fit.

None of them adds detail to flat areas.

## Implementation

`mod.c` handles the `present` event (`C2rPresent` in `mods/api/chroisen2r_mod.h`). It fills an output picture and says how the port should scale it. If the port can enlarge pixels itself (`can_prescale`), Sharp asks for that instead. When the size doesn't fit or something else is wrong, the mod declines and the port shows the original picture.
