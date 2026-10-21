# Dragon Grove

Dragon Grove is a custom 512 x 512 Buu's Fury training courtyard built with the game's own scenery. It contains two capsule houses, eight palms, paths, a central dirt training square and a blue takeoff marker. Buildings, palm trunks and map edges have collision; the paths and court are walkable. The room uses 257 static terrain tiles and no new shared OBJ graphics bank.

- Map ID: **779** in the installed project ROM (the builder uses the next unused map ID).
- Native identity: area **22**, room **200** if free.
- Landing arrival: **256,344**.
- Takeoff pad center: **256,416**. Stand on the blue arrow and press A, facing any direction.
- Flying-world landmark: yellow capsule house, center **2688,1376**, on the eastern mainland.
- Landing rectangle: **2640,1328 to 2736,1424**. Descend with A into its low landing band (Z 1-15).
- Name on the flying world: **Dragon Grove**.

The original New Game opening and all existing room records are preserved. The flying world gains one unconditional landing and one icon that reuses an original graphic. The in-game Options debugger is refreshed to include the new room. Capsule houses are scenery; no interior story rooms are added.

Four native directional interaction predicates share the pad's takeoff script, so every facing direction works. Takeoff fades out, calls native travel to the flying world and fades back in. Landing places the player clear of the pad, preventing an immediate return loop. Gameplay tests walk between the arrival and pad, take off and land four times with both normal Goku and Vegeta, checking room, arrival coordinates, retained character and restored control each time.

`Tools/create_dragon_grove.cpp` builds a candidate separately from the input and runs those checks before installation. Run the compiled builder from Build:

```bat
create_dragon_grove.exe INPUT.gba OUTPUT.gba EVIDENCE_DIRECTORY
```

Local scenery packs under Tilesets and mgba_libretro.dll are required. The builder rejects a second Dragon Grove rather than silently adding duplicates. Generated ROMs and game artwork remain local and are excluded from Git.
