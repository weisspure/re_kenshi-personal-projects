@echo off
call "%~dp0build.bat"
if errorlevel 1 exit /b %ERRORLEVEL%

echo.
echo === RaceChange test cases ===
"%~dp0x64\Release\RaceChange_Tests.exe" --order decl --list-tests 2>&1
if errorlevel 1 exit /b %ERRORLEVEL%

echo.
echo === RaceChange scenario report ===
"%~dp0x64\Release\RaceChange_Tests.exe" --rng-seed 1 --order decl --success 2>&1
exit /b %ERRORLEVEL%
