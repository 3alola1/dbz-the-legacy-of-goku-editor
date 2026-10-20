@echo off
call "%~dp0Tests\run-checks.cmd"
exit /b %errorlevel%
