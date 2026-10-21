# Selection, exits and scenery library

These GBA maps use background layers, placed actors/props, and separate collision and script regions. A drawn house can span several layers; it is not necessarily one game object with a ground/border attribute.

## Keyboard controls on the map

| Key | Action |
| --- | --- |
| A | Switch top-only / full-stack selection |
| E | Show or hide exits in green |
| Shift+E | Show or hide collision rectangles |
| O | Show or hide blocked movement cells |
| Shift+drag | Select an area |
| Ctrl+C / Ctrl+V | Copy / place the selection |
| Delete | Delete the selected objects/tiles |
| Ctrl+Z | Undo |

Top-only is the default. An NPC/prop click selects that object without its ground. For a terrain rectangle, only the highest visible nonblank tile at each cell is captured; lower layers and movement masks are preserved. Hidden collision/script regions are not silently selected. A preserves an existing Shift rectangle when changing its selection depth.

Full-stack selection includes visible terrain layers and visible objects at the position. The selection dropdown still offers current-layer and objects-only modes. Solo/hidden-layer settings apply to selection.

## One exit covering a whole area

1. Shift-drag the trigger area.
2. Right-click inside it and choose **Add exit covering selected area**.
3. Pick the destination map and click its preview for the arrival point.
4. Use exact arrival to send every point in the zone to one position, or relative arrival to preserve the offset inside the zone.
5. Confirm and Ctrl+S to save.

The full selected rectangle becomes one native exit zone. E shows its bounds. Entry state 0 is automatic; 1 selects the first destination room state.

## Ready-made tilesets

Open **Tilesets Palette** in the left palette. The project loads `Tilesets/` and its category subfolders even though the ROM is stored in `Games/`.

- Trees: 3 palms and a Lookout evergreen.
- Houses: red/lavender capsule houses and a complete thatched village house.
- Buildings: Z-Mart, two city shops/offices, and a village well.
- Grounds: city/forest grass, pavement, road, dirt, Lookout floor, and indoor flooring.

There are 18 catalog stamps plus any personal tilesets. Object cutouts omit ground and incidental scenery; they carry their source path masks. Ground patches are 32 x 32 pixels. Buildings are decorative scenery; attach exits or native scripted-door templates separately for interactions.

Click a stamp, then click the map to place copies. Right-click pauses placement; Space restores the brush. Compatible destination layers and available GBA tile-palette space are required.

`Create Tilesets.cmd` rebuilds the catalog from the local game and writes `.bftileset` and BMP previews under `Tilesets/`. Animated terrain is captured as its preview frame. Catalog image data stays local and is excluded from GitHub; the generation source is versioned.

## Expanded studios and brush controls

See [Studio-Libraries.md](Studio-Libraries.md) for held-click painting, Shift+right-drag fill, palette reveal, 113 environment tilesets, both flying-world editors, separate LoG II conversations, NPC story links and complete portrait search.

## Cross-room graphics and level doors

**Map > RAW tiles from any room** imports terrain from either library as a brush with actual pixels. **Map > Add / Edit level door** shows artwork and controls character/level requirements. New doors include native collision and opening behavior.
