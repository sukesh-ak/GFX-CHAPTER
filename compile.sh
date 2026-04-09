#!/bin/bash

# Create output directory if it doesn't exist
mkdir -p output

echo "Compiling all C files..."
echo "========================"

# Loop through all .c files in current directory
for file in *.c; do
    # Skip if no .c files found
    [ -f "$file" ] || continue

    # Get filename without extension
    basename="${file%.c}"

    echo "Compiling $file..."

    # Compile with both -lX11 and -lm (math library)
    # The -lm won't hurt even if not needed
    gcc "$file" gfx/simplegfx.c -o "output/$basename" -lX11 -lm

    if [ $? -eq 0 ]; then
        echo "  ✓ output/$basename"
    else
        echo "  ✗ Failed to compile $file"
    fi
done

echo ""
echo "Compiling math-samples..."
echo "========================"

# Loop through all .c files in math-samples directory
for file in math-samples/*.c; do
    # Skip if no .c files found
    [ -f "$file" ] || continue

    # Get filename without extension
    basename="$(basename "${file%.c}")"

    echo "Compiling $file..."

    gcc "$file" gfx/simplegfx.c -I. -o "output/$basename" -lX11 -lm

    if [ $? -eq 0 ]; then
        echo "  ✓ output/$basename"
    else
        echo "  ✗ Failed to compile $file"
    fi
done

echo "========================"
echo "Compilation complete! Executables are in the output/ directory."
