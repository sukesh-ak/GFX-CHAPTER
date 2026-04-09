@echo off
REM Windows batch file to compile all C files

REM Create output directory if it doesn't exist
if not exist output mkdir output

echo Compiling all C files...
echo ========================

REM Loop through all .c files in current directory
for %%f in (*.c) do (
    echo Compiling %%f...

    REM Compile with both -lX11 and -lm (math library)
    gcc "%%f" gfx/simplegfx.c -o "output/%%~nf" -lX11 -lm

    if errorlevel 1 (
        echo   X Failed to compile %%f
    ) else (
        echo   + output/%%~nf
    )
)

echo.
echo Compiling math-samples...
echo ========================

REM Loop through all .c files in math-samples directory
for %%f in (math-samples\*.c) do (
    echo Compiling %%f...

    gcc "%%f" gfx/simplegfx.c -I. -o "output/%%~nf" -lX11 -lm

    if errorlevel 1 (
        echo   X Failed to compile %%f
    ) else (
        echo   + output/%%~nf
    )
)

echo ========================
echo Compilation complete! Executables are in the output/ directory.
pause
