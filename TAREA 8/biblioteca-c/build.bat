@echo off
set CC="C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe"
set CFLAGS=-Wall -Wextra -pedantic -std=c11 -Iinclude
if not exist bin mkdir bin
%CC% %CFLAGS% -o biblioteca.exe src\main.c src\util.c src\fecha.c src\validacion.c src\libros.c src\personas.c src\prestamos.c src\store_json.c src\tui.c
if errorlevel 1 exit /b 1
echo Build OK
