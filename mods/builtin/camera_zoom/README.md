# Camera zoom

Adds five zoom presets and a separate slider in 5 percent steps. Fill small rooms optionally raises the map-fit cap in rooms (see below); outdoor maps keep the normal rule. The original three-distance option remains available when disabled.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Settings

```text
setting = percent slider 200 "Zoom" min=50 max=200 step=5 unit=% binding=camera legacy=camera_zoom_percent
```

```text
setting = fill_rooms toggle off "Fill small rooms" "In houses, castles, caves and dungeon rooms like them, zoom in so the room fills the screen. Outdoors keeps your zoom." legacy=camera_zoom_fill_rooms
```

## Fill small rooms

Without Fill, a map narrower than the view zooms in to fill it only up to 150 %; past that the chosen
distance stays and the map sits between black bars. With Fill on, rooms fill the view up to 200 %.
Outdoor maps always get the normal rule, Fill or not.

The game has no indoor flag (`data/mapname.dat` only says town, field or dungeon room, and many dungeon
rooms are forest or desert). A map counts as a room when its first object set, the walls and furniture
it loads, is one of 6 (castle, basement, catacomb), 9 (cave), 14 or 16 (house) or 18 (castle room). The
host passes those selectors in `C2rGameView.map` / `C2rSceneEvent.map`; a host without them keeps the
old behaviour.

On a 1030x480 view (2316x1080 phone): a 30x30 house or castle room needs 172 %, so Fill shows it at
172 % and without Fill it keeps your zoom with bars. A 30x30 forest or a forest dungeon room keeps
your zoom with bars either way. A 40x30 castle needs 129 %, under the 150 % cap, so it fills either way.

## Implementation

Native code retains the camera fit arithmetic and bilinear pixel loop without per-pixel Lua calls. It receives public scene snapshots and requests scope updates through the API.
