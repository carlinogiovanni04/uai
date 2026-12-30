@echo off
setlocal enabledelayedexpansion

set "CC=cl.exe"
set "CFLAGS=-nologo -Zi -FC -Od -Iinclude -I..\base\include -I..\base\vendor\c_d2d_dwrite"
set "LIBS=User32.lib"

set "OUT_DIR=bin_win32"
set "OUT=%OUT_DIR%\example.exe"
set "SRC=examples\example.c src\uai_button.c src\uai_helpers.c ..\base\src\renderer.c ..\base\src\arena.c ..\base\src\input.c ..\base\src\platform\win32\win32_memory.c ..\base\src\platform\win32\win32_renderer.c ..\base\src\string8.c"

if not exist "%OUT_DIR%" mkdir "%OUT_DIR%"

"%CC%" %SRC% %CFLAGS% -Fe:"%OUT%" -link %LIBS%
if errorlevel 1 exit /b %errorlevel%

echo Built %OUT%
endlocal
