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

Imports reserve both native animation slots and the screen-map buffer in background VRAM. The game's loader uses 896 BG tile slots, with animation strips sharing that space; treating all 1024 tile-word IDs as available corrupts the actual game. The importer reuses identical/flipped tiles and free slots, releases the tiles being replaced before importing their replacements, and can reclaim fully obscured static lower-layer cells. Animated, scaled and blended covering layers are excluded from that opacity optimization. Visible scenery remains unchanged outside the painted area; undo restores the whole transaction, including hidden layers. If the remaining distinct visible graphics exceed memory, placement fails without modifying the document.

Normal tile grids grow automatically at the stamp location. Missing normal background layers are materialized and saved with native layer headers. Ground stamps use the room's normal ground layer rather than assuming the same layer number in both source rooms. Special scaled/affine backgrounds retain their native restrictions.

The regression compares 140 ground placements with their previews across four room layouts, then saves/reopens them. A West City import also runs 480 frames in mGBA and checks actual VRAM bytes. Each of the 113 environment stamps is tested on a clean compatible canvas; this does not imply all of them can simultaneously fit into an already full room. Older striped areas should be undone or repainted with the corrected brush.

Painting now patches the changed area without serializing the ROM on each mouse move, rebuilding the full map bitmap, or copying the entire undo stack. Palette/inspector updates finish once per stroke. The local GUI benchmark measured 60 individual item clicks in 232 ms and 40 ground stamps in 343 ms, with undo and the cached terrain bitmap checked.

The Add new flying-world landing dialog includes a checkerboard icon preview. Selecting a source icon updates the preview and its actual pixel dimensions; No additional icon clears it. Previewing does not add or change an icon until OK.
