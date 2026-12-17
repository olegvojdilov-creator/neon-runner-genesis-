@echo off
setlocal

if "%GDK%"=="" (
  echo ERROR: GDK is not set. Point it to your SGDK installation using forward slashes.
  exit /b 1
)

if "%GDK_WIN%"=="" (
  echo ERROR: GDK_WIN is not set. Point it to your SGDK installation using Windows path syntax.
  exit /b 1
)

if not exist "%GDK_WIN%\bin\make.exe" (
  echo ERROR: SGDK make.exe was not found at "%GDK_WIN%\bin\make.exe".
  exit /b 1
)

if not exist "%GDK%/makefile.gen" (
  echo ERROR: SGDK makefile.gen was not found at "%GDK%/makefile.gen".
  exit /b 1
)

call "%GDK_WIN%\bin\make.exe" -f "%GDK%/makefile.gen" %*
if errorlevel 1 exit /b %errorlevel%

echo.
echo Build finished. Check the out directory for rom.bin.
endlocal
