# Flying worlds, dialogue and reusable scenery

Everything here is a native C++/wxWidgets window.

## Brushes and palette lookup

Hold the left mouse button to paint. RAW terrain, blocked paths, items, creatures, saved tilesets and scripted templates support continuous strokes. New object copies are spaced by their brush dimensions (creatures use a 16-pixel grid). Repeated hover over the same stroke cell does not stack duplicates. A stroke is one undo action.

Shift + right-drag fills a rectangle using the current brush, including when selection mode has paused it. RAW and path fills stay within the rectangle regardless of pencil size. Shift + left-drag still selects objects/terrain. Plain right-click pauses drawing; Space restores the chosen brush.

Right-click an item or creature and choose **Select object in palette**. This reveals and highlights it, clearing an incompatible source/search filter. **Select RAW tile** and the per-layer submenu reveal the exact terrain ID and scroll to it. Neither context pick resumes drawing until Space.

Saved tilesets now have search. Selecting a stamp keeps the list selection visible. The existing 18 scenery stamps are joined by 258 reusable item brushes and 60 foreground scenery cutouts. Item names come from the game's item records. The two source libraries have separate item/scenery subfolders. Each generated stamp embeds its terrain pixels for use in another compatible room; native 1024 tile/255 actor/255 prop limits are checked before saving.

## Flying World Map

Open **Map > Flying World Map editor**. This is the screen where the character flies between areas, rather than the ordinary map list.

- Buu's Fury: room 019, 19 literal landing variants across its scripted trigger regions.
- LoG II: original The World / room 176, 13 landing destinations.

Click a marker or choose a route, search for a destination room, then edit entry state and spawn coordinates. Apply changes stages them in that source game's workspace. **Save selected game's ROM** writes only that game. Buu's Fury uses the currently opened ROM; LoG II uses its separate USA source ROM under Games (or one chosen by the user).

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

The check suite includes separate-game dialogue isolation, all portrait assets, formatted text, every literal landing branch saved/reopened independently, and condition preservation. A modified Buu's Fury landing also executes in mGBA and finishes at its translated landing position. Native GUI smoke checks cover the new windows, search, applying dialogue/destination edits without writing before Save, continuous painting, rectangle fill, undo and palette reveal. Every new item/scenery stamp was placed in a different room and saved/reopened.

Format research reference: [Arefu/Legacy](https://github.com/Arefu/Legacy/tree/75476e430b80675bd05b33edb9e09229e31001ff). Runtime data and generated graphic assets stay local and are excluded from the source repository.
