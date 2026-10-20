@echo off
if "%~1"=="" (
 start "" "%~dp0App\DBZ Map Editor.exe" "%~dp0Games\Dragon Ball Z - Buu's Fury (USA).gba"
) else (
 start "" "%~dp0App\DBZ Map Editor.exe" %*
)
