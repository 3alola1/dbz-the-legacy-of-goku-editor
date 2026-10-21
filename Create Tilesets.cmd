@echo off
setlocal
cd /d "%~dp0"
if not exist Build mkdir Build
call "Source\compiler-env.cmd"
if errorlevel 1 exit /b 1
cd Build
cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DNOMINMAX /I"..\Source" "..\Tests\create_tilesets.cpp" /Focreate_tilesets.obj /Fe:create_tilesets.exe
if errorlevel 1 exit /b 1
create_tilesets.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DNOMINMAX /I"..\Source" "..\Tests\create_extra_tilesets.cpp" /Focreate_extra_tilesets.obj /Fe:create_extra_tilesets.exe
if errorlevel 1 exit /b 1
create_extra_tilesets.exe
exit /b %errorlevel%
