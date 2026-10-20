@echo off
setlocal
cd /d "%~dp0.."
if not exist Build mkdir Build
call "Source\compiler-env.cmd"
if errorlevel 1 exit /b 1
cd Build
copy /Y "..\App\mgba_libretro.dll" . >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DNOMINMAX /I"..\Source" "..\Source\import_legacy.cpp" /Foimport_legacy.obj /Fe:import_legacy.exe
if errorlevel 1 exit /b 1
import_legacy.exe "..\Games\Dragon Ball Z - Buu's Fury (USA).gba.bak" "..\Games\Dragon Ball Z - The Legacy of Goku II (USA).gba" legacy-candidate.gba
if errorlevel 1 exit /b 1
for %%T in (test_legacy test_legacy_actions test_legacy_exits test_legacy_variants test_scene_share test_actions test_top_selection test_area_exit) do (
 cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DNOMINMAX /I"..\Source" "..\Tests\%%T.cpp" /Fo"%%T.obj" /Fe:"%%T.exe" /link winmm.lib
 if errorlevel 1 exit /b 1
)
test_legacy.exe "..\Games\Dragon Ball Z - Buu's Fury (USA).gba.bak" legacy-candidate.gba --quick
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
test_actions.exe "..\Games\Dragon Ball Z - Buu's Fury (USA).gba.bak"
exit /b %errorlevel%
