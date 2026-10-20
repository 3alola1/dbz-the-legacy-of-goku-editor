# DBZ The Legacy Of Goku — Map & Cinematic Editor

Native Windows C++17 / wxWidgets editor for **Dragon Ball Z: Buu's Fury (USA)**, with imported Legacy of Goku II asset libraries. Opens and saves the Buu's Fury `.gba` directly. The runtime uses native controls and an mGBA libretro core for live previews.

## Open the local package

- **Open Map Editor.cmd** opens `Games/Dragon Ball Z - Buu's Fury (USA).gba`.
- **Open Cinematic Studio.cmd** opens the montage and scene editor.
- The game retains its **original New Game opening**. The Goku/Hercule/Dende quest is an optional project in `Scenes/`.
- Ctrl+S overwrites the opened game and preserves its first `.bak`. The existing retail backup is in `Games/`.

## Folder layout

| Folder | Contents |
| --- | --- |
| App | One current editor executable and its required runtime DLLs |
| Games | Your edited game, original backup, save, and Legacy II source ROM |
| Source | Native editor, importer, headers, icon and brush assets |
| Tests | Import, exits, action, scene-sharing and game execution checks |
| Docs | Porting details and known limits |
| Scenes / Tilesets | Reusable scene projects, scripts and map selections |
| SpriteEdits | Existing PNG sprite-edit projects |
| LocalReference | Friend's assembly/decompilation files and format research |
| Build | Generated compiler/test output |
| Licenses | Third-party notices |

Git tracks editor source, build scripts, docs and authored scene scripts. Local runtimes, ROMs, saves, extracted game data and reference folders are excluded.

## Features

Layer/object selection scopes; RME-style palette and brushes; NPC/item placement; room exits and sizes; movement masks; reusable tilesets; room music; debugger; cinematic timeline; dialogue portraits; facing and movement; action presets; fades; live main-character control; whole-scene script sharing.

The merged local game has 779 map entries, 447 appearances, 258 prop graphics, 97 music tracks and 128 sound effects. Imported Legacy II quest logic, original enemy AI and some character-specific abilities remain incomplete. See `Docs/Legacy-II-Import.txt`.

## Build

Install Visual Studio C++ build tools with a Windows SDK and wxWidgets 3.3.1 x64 release libraries. This checkout defaults to the user's existing libraries at `F:\Tools\RME\vcpkg_installed`.

```bat
build.cmd
```

For another library directory:

```bat
set VCPKG_INSTALLED_DIR=C:\path\to\vcpkg_installed
build.cmd
```

Build output goes to `App/DBZ Map Editor.exe`; intermediate files go to `Build/`. The local package includes `App/mgba_libretro.dll`. A source-only clone must supply that core separately to enable live game previews; ordinary map editing does not require the core.

## Verify

`Run Checks.cmd` builds test programs under `Build/`, generates a separate candidate from the retail backup and Legacy II ROM in `Games/`, and runs the native regressions. It does not overwrite the main game. GUI smoke checks are also available through `App/DBZ Map Editor.exe --smoke <game.gba>`.

## Selection and scenery library

**A** toggles top-only/full-stack selection; **E** shows exits, **Shift+E** collision regions, and **O** blocked paths. Shift-select an area and use **Add exit covering selected area** to make one large exit zone.

The local Tilesets Palette includes 18 ready-made trees, houses, buildings and ground patches. `Create Tilesets.cmd` regenerates them from the local ROM. See [Map tools](Docs/Map-Tools.md).

## Scene sharing

Use **Copy whole scene** and **Paste scene script** in Cinematic Studio, or open a `.bfscene` file. Matching game resources are required. **Use as NEW GAME opening** is an explicit opt-in; leave it unchecked to preserve the default opening.

## License and credits

GPL-3.0-or-later for this editor source and the reused RME brush resources. Original RME notices remain with the assets. mGBA and other runtime libraries retain their own licenses; see `Licenses/` and `THIRD-PARTY.md`. Game resources are supplied locally by the user.
