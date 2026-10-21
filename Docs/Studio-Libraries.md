# Flying worlds, dialogue and reusable scenery

Everything here is a native C++/wxWidgets window.

## Brushes and palette lookup

Hold the left mouse button to paint. RAW terrain, blocked paths, items, creatures, saved tilesets and scripted templates support continuous strokes. New object copies are spaced by their brush dimensions (creatures use a 16-pixel grid). Repeated hover over the same stroke cell does not stack duplicates. A stroke is one undo action.

Shift + right-drag fills a rectangle using the current brush, including when selection mode has paused it. RAW and path fills stay within the rectangle regardless of pencil size. Shift + left-drag still selects objects/terrain. Plain right-click pauses drawing; Space restores the chosen brush.

Right-click an item or creature and choose **Select object in palette**. This reveals and highlights it, clearing an incompatible source/search filter. **Select RAW tile** and the per-layer submenu reveal the exact terrain ID and scroll to it. Neither context pick resumes drawing until Space.

Saved tilesets have search and reveal their selected list entry. The active library has 113 environment stamps: 18 original selections, 60 scenery cutouts, 28 ground/street size variants and seven mirrored house/building variants. Generated item-brush packs were removed from the active Tilesets folder. Each stamp embeds terrain pixels for another compatible room; native tile/object limits are checked before saving.

**Map > RAW tiles from any room** opens a searchable room browser with game filters, a room preview and RAW palette. Select a tile or click the preview, then Import and paint. Identical pixels are reused; differing graphics get free native bank slots even when source/destination IDs collide. The source room stays unchanged.

## Flying World Map

Open **Map > Flying World Map editor**. This is the screen where the character flies between areas, rather than the ordinary map list.

- Buu's Fury: room 019, 19 literal landing variants across its scripted trigger regions.
- LoG II: original The World / room 176, 13 landing destinations.

Wheel zooms at the pointer; middle drag pans. Fit world, 1:1 and +/- controls are available. Actual icons are shown: 94 graphic pieces in Buu's Fury and 13 in LoG II. Use the Map icons tab to select/drag one. **Edit icon pixels / PNG** opens a native palette editor with pencil/erase, zoom, undo/redo and PNG import/export. Imported PNGs keep their dimensions and use the game's palette. Shared graphics are copied before editing, preserving other icons.

**Add new landing place** creates an independent travel trigger in free world space. Shift+left-drag supplies its rectangle. Choose destination/state and arrival coordinates; optionally copy an icon. New landings are always available; original conditions remain on existing routes. Ctrl+Z/Y undoes/redoes world edits.

Click a landing or choose a route, search for a room, then edit entry state, spawn coordinates and the world rectangle. Apply changes stages them in that source game's workspace. **Save selected game's ROM** writes only that game. Buu's Fury uses the currently opened ROM; LoG II uses its separate USA source ROM under Games (or one chosen by the user).

Original trigger conditions and script branches are preserved. Each conditional destination is listed separately with its original script label. Simple Buu's Fury landing camera and movement commands follow the spawn displacement; shared choreography in conditional branches remains original. Spawn coordinates are before the native landing movement. Story callbacks that do not contain a literal room command remain under the story/script editors, rather than being replaced with a guessed destination.

The missing imported LoG II world terrain was caused by treating its special 16 x 13 chunk layer as empty. The importer now translates all 208 chunks to Buu's Fury's equivalent layer format. The dedicated world view uses this complete terrain.

## Separate LoG II dialogue library

Open **Story > LoG II conversations (separate game)**. It indexes 367 conversation resources with 500 source references: all 242 talkable NPC records, 27 enemy dialogue events, 154 interaction references and 77 pickup references. Nested conversations are included. Categories, text/map/address search, step lists, original action scripts, portraits and text editing are available.

Plain, compressed and formatted text are editable. All 52 compressed formatted occurrences were decoded as an external argument script followed by inline compressed text. Saving emits the verified plain formatted equivalent and retains the argument code, next-step indices and links. Formatted fields such as %s and %d must keep their original types/order. Original LoG II uses one-byte signed script branches and a different function table; it is not passed to Buu's Fury's VM.

This window saves the **original LoG II source ROM only**. It does not attach LoG II quests/flags to Buu's Fury NPCs or port the original campaign logic into the merged game. Imported LoG II scenery/appearances in Buu's Fury remain distinct from LoG II's separate story runtime. A backup is created before the first explicit source-game save.

## NPCs, portraits and music

Click a creature to see its actual spawn condition and direct conversation/scene references in Properties. Imported LoG II actors show their source record's condition and conversation. **Open linked conversation** opens the appropriate game's editor. There is no invented single chapter assignment: the games use flags and room states, and an NPC may be controlled by multiple conditions or room triggers.

Both story studios have **Browse all character icons**. All 155 Buu's Fury portraits and all 107 LoG II portraits are available in their respective game workspaces, including nonplayable characters and expressions. Search by character name or portrait ID. The classic dialogue preview now uses the actual portrait instead of a full-body sprite.

Music search matches source game, numeric ID and actual room names that use a track. The ROM contains no official soundtrack-title strings; tracks without a room association are explicitly labelled as unlabelled scene/menu music.

## Validation

The check suite includes separate-game dialogue isolation, all portrait assets, formatted text, every literal landing branch saved/reopened independently, and condition preservation. A modified Buu's Fury landing also executes in mGBA and finishes at its translated landing position. Native GUI smoke checks cover the new windows, search, applying dialogue/destination edits without writing before Save, continuous painting, rectangle fill, undo and palette reveal. All 113 environment stamps pass cross-room placement and save/reopen. Both games pass isolated icon edits and new landing save/reopen; a new Buu's Fury landing executes in mGBA. RAW tests cover both libraries. Native door tests verify an unmet requirement stays blocked and a met requirement opens the collision mask. All five effect presets run in mGBA. Previews leave source ROMs unchanged.

Format research reference: [Arefu/Legacy](https://github.com/Arefu/Legacy/tree/75476e430b80675bd05b33edb9e09229e31001ff). Runtime data and generated graphic assets stay local and are excluded from the source repository.

## Level doors and effect previews

**Map > Add / Edit level door**, also on the context menu, links the native scene-518 character/level check with its visible marker and artwork. Editing updates both records. New doors include closed-door artwork, markers, interactions and blocking/unblocking scripts. Imported scenery rooms use Buu's Fury's runtime; original LoG II quest logic is not ported.

Adding an Effect action in Cinematic Studio opens a native live mGBA preview on the chosen actor in the current room. Choose preset 0-4, replay, then Add. Cancel adds nothing. The preview loops using an in-memory ROM, never changes the opening or writes a ROM, and stops the previous live preview while using the core.

## In-game Options debugger

The local Buu's Fury ROM includes **Start > Options > Game Debugger**. The ARM7TDMI patch uses the game's font and menu renderer. Choose character/outfit and/or room, entry state, arrival X/Y and facing. Up/down selects a row, left/right changes it, L/R pages by ten, A applies and B returns to Options. Travel queues a native script after the pause menu closes. Imported playable forms and maps are included; original story flags still apply.

**Debugger > Install / update in-game Options debugger** stages the patch for another supported USA ROM; Ctrl+S saves normally. Saving refreshes an installed debugger's character/map list after New map or other edits. The prior local ROM is in `Games/backup/Before-in-game-debugger.gba`; its original opening pointer is preserved.

Assembly: `Source/ingame_debugger.s`. Generated bytes are committed in `Source/ingame_debugger_code.hpp`; normal C++ builds require no assembler/Python. To regenerate the ARM bytes, install keystone-engine and run `Tools/build_ingame_debugger.py`. `Tools/install_ingame_debugger.cpp` provides a native installer with backup, staged verification and atomic replacement.

## Cross-room graphics correction

Imports first reuse identical/flipped, unused and fully hidden static tiles. When a room needs more than 896 static BG slots, Save installs a native ARM7TDMI tile pager for that room. The room can address up to 16,383 virtual tiles using the unused palette bits of its 8bpp text-map cells. Only the visible tiles occupy BG VRAM. Native animation slots, fixed/affine backgrounds and the screen-map buffer remain reserved. The original collision chunks and layer transforms remain active. Camera movement updates newly visible strips; graphics upload through DMA. A reserved offscreen map word detects native menu restoration and reloads the paged tiles when play resumes. The extension is included in the saved .gba and does not require a special emulator.

The save planner checks every 31-by-21 tile viewport in each paged layer and assigns disjoint physical cache slots. This removes the old room-wide tile ceiling; it cannot increase the hardware's simultaneous video memory. A scene whose combined layer budgets exceed that memory is rejected atomically. Extended IDs require a normal text layer; affine layers retain their native 8-bit tile IDs. The ROM still has the GBA's 32 MB address limit.

Normal tile grids grow automatically at the stamp location. Missing normal background layers are materialized and saved with native layer headers. Ground stamps use the room's normal ground layer rather than assuming the same layer number in both source rooms. Special scaled/affine backgrounds retain their native restrictions.

The regression compares 140 ground placements with their previews across four room layouts, then saves/reopens them. A West City import also runs 480 frames in mGBA and checks actual VRAM bytes. Each of the 113 environment stamps is tested on a clean compatible canvas; this does not imply all of them can simultaneously fit into an already full room. Older striped areas should be undone or repainted with the corrected brush.

Painting now patches the changed area without serializing the ROM on each mouse move, rebuilding the full map bitmap, or copying the entire undo stack. Palette/inspector updates finish once per stroke. The local GUI benchmark measured 60 individual item clicks in 232 ms and 40 ground stamps in 343 ms, with undo and the cached terrain bitmap checked.

The Add new flying-world landing dialog includes a checkerboard icon preview. Selecting a source icon updates the preview and its actual pixel dimensions; No additional icon clears it. Previewing does not add or change an icon until OK.


Native interaction and world-map update (October 2026): the map canvas caches its scaled terrain viewport, door labels and selected sprite artwork. Cursor movement only changes the brush when its snapped cell changes. Hold left-click to paint; Shift-left-drag fills in drawing mode. In selection mode Shift-drag replaces a rectangle selection and Ctrl+Shift-drag extends it. D and Delete remove the selection; Ctrl+D duplicates. Modifiers pressed during a held stroke keep the stroke active.

In Flying World Map Studio, right-click empty space and choose Add landing place here. Move the pointer to size the anchored rectangle, then click to open the landing's destination/area/icon dialog. Escape cancels. Right-click an existing landing to delete it; Ctrl+Z restores the operation. Deletion preserves other routes/conditions and does not renumber icon regions referenced by native scripts. Icons remain independent: deleting a landing leaves its artwork in place; use the icon context menu to hide artwork separately. The icon chooser includes both games and previews the chosen graphic in the destination game's palette; each game still saves independently.

The paging regression automatically converts a saturated native room, saves/reopens a 1,393-tile room, and compares over 119,000 actual VRAM tiles across camera travel and pause/resume. The runtime uses a sparse per-layer lookup to keep RAM usage proportional to the visible cache, rather than to the virtual room directory. Normal C++ builds use the committed generated bytes; regenerate them with `python Source/build_tile_stream.py [path-to-zig.exe]` when changing the freestanding ARM C runtime.

Landing destinations now have **Choose destination on map...** in both Add and the selected landing inspector. Search a room, choose its entry state, then click the rendered scenery to set the arrival marker; wheel zoom and middle-button pan work there too. Both games use their own scenery. **Landing area name (shown in game)** edits the native flying-world label, including rooms without an existing area title. Names are limited to 60 printable English characters supported by the native font. Added text expands the native title directory without changing earlier text IDs.

New destinations are inserted before the native full-world fallback zone, which previously intercepted descent over added places. Opening the world editor also stages an ordering repair for older added destinations; Ctrl+S saves it to the selected game. The native regression descends into a newly added landing, checks its chosen room and arrival, verifies playable movement, and confirms both games retain all original area text after adding a custom name.

Paged saves preserve the native static graphics-directory boundary, including the animation reservation. The runtime regression opens and closes Status repeatedly both before and after travelling around the room.

The final native canvas check drew 120 frames with a moving item brush in about 1.12 seconds, without rebuilding the scaled terrain cache. Sixty separate item clicks took 279 ms and forty ground stamps took 435 ms on the test machine.

## Free world icons, height and imported takeoff points

Choose **Map icons**, then click and drag an icon to move it like an ordinary map object. This saves only its artwork position; landing rectangles, destination rooms, arrival coordinates and conditions stay unchanged. Undo/redo works per move. Right-click an icon to select/move it, hide it or reuse it as a brush.

**Decorative icon brush...** opens a searchable gallery from both games with a preview. Click the world repeatedly to stamp independent artwork. Escape or right-click ends the brush. Decorative icons create no landing destination. Copies with identical artwork reuse graphics; painting a copy's pixels keeps the others unchanged. Native script-referenced icon indices remain stable. Deleting a landing also leaves independent artwork intact.

Buu's Fury has three native icon elevation presets: ground Z 0, raised Z 60 and high Z 110. Change **Icon Z / height**, then **Apply icon position / height**. The **Icon heights** overlay labels these values. Standalone LoG II uses its original flat renderer, so its height control is disabled. The height class is byte 22 of each native icon record; byte 23 controls initial visibility and is enabled for new decorative copies.

Landing altitude is separate from icon height. Choose low (Z 1-15), raised (45-75), high (101-199), or preserve the original activation rule, then Apply. **Show player landing target** marks the selected rectangle's center and a suitable player Z. Alt-click moves this editor-only test marker; the inspector reports whether its XY and Z match. Original story conditions still apply. Press A in the flying world to descend/land.

The importer now converts all 15 original LoG II takeoff interactions into simple native Buu's Fury takeoff pads in the imported rooms. Press A on a pad to enter Buu's Fury's flying world with normal altitude controls. It copies the source interaction rectangle and flight arrival XY, without importing campaign flags, conversations or quests. Opening an older merged ROM stages missing pads in memory when its separate LoG II source is available under Games; Ctrl+S saves normally. The world inspector also has **Repair imported LoG II flight points**. Existing custom interactions at those rectangles are preserved.

Native runtime regressions verify all three icon heights, all three landing altitude bands (including rejected wrong-height landings), independent icon positions and graphics, and three original imported takeoff pads. GUI smoke checks exercise icon search/preview, repeated placement, actual mouse-down/up dragging, height editing, undo and player target feedback.
