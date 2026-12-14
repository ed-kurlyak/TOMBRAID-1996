@echo off
set WATCOM=C:\WATCOM10
set PATH=%WATCOM%\BINNT;%WATCOM%\BINW;%PATH%

cd /d "%~dp0"


rem удаляем перед компиляцией TOMBRAID.EXE
del /Q "D:\0.0-WATDOS106_now_decomp\TOMBRAID\TOMBRAID.EXE"

wmake -a -f MAKEFILE

rem копируем откомпилированный TOMBRAID.EXE в папку с игрой
copy /Y "D:\0.0-WATDOS106_now_decomp\TOMBRAID\TOMBRAID.EXE" "D:\0.0-TOMBRAID\"

pause