# Maps Properties

Open **Map > Maps Properties**. This window manages every room in the currently selected Buu's Fury ROM, including its imported LoG II content. The game selector is a category filter inside this same ROM.

Search by room name, numeric map ID or room number. Select a row to see its scenery preview, dimensions, room states, creatures, items, interactions, music and starting position. Edit the name and choose Buu's Fury or Legacy of Goku II, then **Apply name / category**. Names use the game's printable English font and are limited to 60 characters. Names and category overrides persist inside the GBA, including original imported rooms.

**Add new map** clones the chosen scenery template into a free room, using the selected category. It starts without the template's scene triggers or exits. **Open in editor** applies the staged changes in memory and opens the chosen map. **Save changes to ROM** writes the selected ROM through the normal backup/save process. Undo/redo is available before saving.

**Delete map** moves the room to **Deleted maps**. Restore it there with **Restore map**. This is recoverable deletion from the active editor/debugger catalogs: room IDs, original room data, existing exits and story references are retained so deletion cannot shift every later map ID or break the campaign. The native flying world is protected. Deletion does not reclaim ROM space or remove existing in-game story/flying-map links.

## Export and import

**Export selected map** writes a `.bfmap` package. It includes every room state, terrain tiles, layer transforms, complete animation frames, static object graphics, collision masks, creatures/items, exits, markers and recognized private interaction/startup scripts. Paging information is rebuilt when an extended-tile room is imported. Internal room graphics are relocated into the target ROM, avoiding stale pointers into the exported map.

External actor behaviors and opaque story resources remain dependencies of the source game. Their expected bytes are checked at import; a map requiring unavailable or changed external resources is rejected with an explanation. This preserves existing game scripts instead of guessing how to transplant an unrelated campaign. The importer targets this editor's native Buu's Fury runtime, including merged LoG II assets; it does not modify the original separate LoG II ROM. A copied room does not automatically gain a flying-world landing—add that separately in Flying World Map Studio.

Import asks for a map name and category, chooses an unused area/room identity, preserves internal graphics and remaps exits that point back to the exported room. Original maps remain unchanged. Story scripts that explicitly refer to another room retain those references.

## Search and debugger input

Single-letter map shortcuts run on the map canvas. Typing F, C, O, X, Z or R into search/name fields no longer invokes menu accelerators. Cut/copy/paste, Delete and undo/redo are routed to a focused text entry; Ctrl+D is ignored while editing text.

In **Debugger > Play / jump to map / change character**, Run starts a temporary session. Click the game screen to activate keyboard controls: arrows move, X is A, Z is B, A/S are L/R, Enter is Start and Backspace is Select. Buttons under the screen provide mouse controls. Buttons release on key-up, mouse capture loss or keyboard focus loss; settings fields keep their normal input behavior.

## Validation

Native package checks compare exact room renders, collision and object counts for West City animations, Kami's Lookout scaled scenery, both states of an imported room, a separate LoG II room, Dragon Grove and a 1,393-tile paged room. An imported Dragon Grove private takeoff script executes in mGBA. GUI checks exercise listing/search/preview, rename/category, delete/restore, package import/export, undo/redo, text routing, debugger keyboard movement, mouse-controller movement and release after focus loss. Source files are unchanged until an explicit save/install.
