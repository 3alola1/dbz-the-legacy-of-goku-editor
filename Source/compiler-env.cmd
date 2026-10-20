@echo off
if defined VSCMD_ARG_TGT_ARCH exit /b 0
if exist "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" (
 call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
 exit /b
)
for /f "usebackq delims=" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "FURY_VS=%%I"
if not defined FURY_VS (
 echo Visual Studio C++ build tools were not found.
 exit /b 1
)
call "%FURY_VS%\VC\Auxiliary\Build\vcvars64.bat"
exit /b %errorlevel%
