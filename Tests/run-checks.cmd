@echo off
setlocal
cd /d "%~dp0.."
if not exist Build mkdir Build
call "Source\compiler-env.cmd"
if errorlevel 1 exit /b 1
set "FURY_ORIGINAL_ROM="
for /r "%CD%\Games" %%F in (*.gba.bak) do if /I "%%~nxF"=="Dragon Ball Z - Buu's Fury (USA).gba.bak" if "%%~zF"=="8388608" set "FURY_ORIGINAL_ROM=%%~fF"
if not exist "%FURY_ORIGINAL_ROM%" (
 echo Original retail backup not found under Games.
 exit /b 1
)
cd Build
copy /Y "..\App\mgba_libretro.dll" . >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DNOMINMAX /I"..\Source" "..\Source\import_legacy.cpp" /Foimport_legacy.obj /Fe:import_legacy.exe
if errorlevel 1 exit /b 1
import_legacy.exe "%FURY_ORIGINAL_ROM%" "..\Games\Dragon Ball Z - The Legacy of Goku II (USA).gba" legacy-candidate.gba
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DNOMINMAX /I"..\Source" "..\Tools\create_dragon_grove.cpp" /Focreate_dragon_grove.obj /Fe:create_dragon_grove.exe /link winmm.lib
if errorlevel 1 exit /b 1
create_dragon_grove.exe legacy-candidate.gba dragon-grove-candidate.gba dragon-grove-checks
if errorlevel 1 exit /b 1
for %%T in (test_map_properties test_flight_points test_world_icon_runtime test_ingame_debugger test_world_tools test_world_activation test_level_doors test_raw_import test_stamp_import test_tile_stream test_effect_preview test_world_travel_runtime test_game_libraries test_extra_tilesets test_item_rendering test_legacy test_legacy_actions test_legacy_exits test_legacy_variants test_scene_share test_actions test_top_selection test_area_exit) do (
 cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DNOMINMAX /I"..\Source" "..\Tests\%%T.cpp" /Fo"%%T.obj" /Fe:"%%T.exe" /link winmm.lib
 if errorlevel 1 exit /b 1
)
test_game_libraries.exe legacy-candidate.gba "..\Games\Dragon Ball Z - The Legacy of Goku II (USA).gba"
if errorlevel 1 exit /b 1
for %%T in (test_flight_points test_world_icon_runtime test_ingame_debugger test_world_tools test_world_activation test_level_doors test_raw_import test_stamp_import test_tile_stream test_effect_preview) do (
 %%T.exe
 if errorlevel 1 exit /b 1
)
test_map_properties.exe
if errorlevel 1 exit /b 1
test_extra_tilesets.exe
if errorlevel 1 exit /b 1
test_item_rendering.exe "%FURY_ORIGINAL_ROM%" legacy-candidate.gba
if errorlevel 1 exit /b 1
test_legacy.exe "%FURY_ORIGINAL_ROM%" legacy-candidate.gba --quick
if errorlevel 1 exit /b 1
test_legacy_actions.exe
if errorlevel 1 exit /b 1
test_legacy_exits.exe
if errorlevel 1 exit /b 1
test_legacy_variants.exe legacy-candidate.gba
if errorlevel 1 exit /b 1
test_scene_share.exe
if errorlevel 1 exit /b 1
test_top_selection.exe
if errorlevel 1 exit /b 1
test_area_exit.exe
if errorlevel 1 exit /b 1
test_world_travel_runtime.exe
if errorlevel 1 exit /b 1
test_actions.exe "%FURY_ORIGINAL_ROM%"
exit /b %errorlevel%
