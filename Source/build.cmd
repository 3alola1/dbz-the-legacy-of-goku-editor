@echo off
setlocal
cd /d "%~dp0"
if not defined VCPKG_INSTALLED_DIR set "VCPKG_INSTALLED_DIR=F:\Tools\RME\vcpkg_installed"
set "FURY_DEPS=%VCPKG_INSTALLED_DIR%\x64-windows"
set "FURY_APP=%~dp0..\App"
if not exist "..\Build" mkdir "..\Build"
if not exist "%FURY_APP%" mkdir "%FURY_APP%"
for %%F in ("%FURY_DEPS%\include\wx\wx.h" "%FURY_DEPS%\lib\mswu\wx\setup.h" "%FURY_DEPS%\lib\wxmsw33u_core.lib" "%FURY_DEPS%\lib\wxmsw33u_aui.lib" "%FURY_DEPS%\lib\wxbase33u.lib") do (
 if not exist "%%~F" (
  echo Missing dependency: %%~F
  exit /b 1
 )
)
call "%~dp0compiler-env.cmd"
if errorlevel 1 exit /b 1
rc /nologo /fo "..\Build\fury.res" fury.rc
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++17 /MD /O2 /utf-8 /DUNICODE /D_UNICODE /D__WXMSW__ /DWXUSINGDLL /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS /I"%FURY_DEPS%\include" /I"%FURY_DEPS%\lib\mswu" native_main.cpp /Fo"..\Build\native_main.obj" "..\Build\fury.res" /Fe:"%FURY_APP%\DBZ Map Editor.exe" /link /SUBSYSTEM:WINDOWS /LIBPATH:"%FURY_DEPS%\lib" wxmsw33u_core.lib wxmsw33u_aui.lib wxbase33u.lib user32.lib gdi32.lib ole32.lib oleaut32.lib comctl32.lib shlwapi.lib shell32.lib version.lib advapi32.lib winmm.lib
if errorlevel 1 exit /b 1
for %%D in (jpeg62.dll liblzma.dll libpng16.dll libsharpyuv.dll libwebp.dll libwebpdecoder.dll libwebpdemux.dll pcre2-16.dll tiff.dll wxbase331u_vc_x64_custom.dll wxmsw331u_aui_vc_x64_custom.dll wxmsw331u_core_vc_x64_custom.dll z.dll) do (
 copy /Y "%FURY_DEPS%\bin\%%D" "%FURY_APP%\%%D" >nul
 if errorlevel 1 exit /b 1
)
echo Build succeeded: %FURY_APP%\DBZ Map Editor.exe
exit /b 0
