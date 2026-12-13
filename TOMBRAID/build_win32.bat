@echo off

rem установить путь к компилятору Watcom 10.6
set WATCOM=C:\WATCOM10
set PATH=%WATCOM%\BINNT;%WATCOM%\BINW;%PATH%

rem  устанавливаем путь где находиться этот BAT файл
cd /d "%~dp0"

wmake -a -f MAKEFILE

pause