/**
 * @file m-square-grid.c
 * @brief Creating coordinate grids using evenly spaced lines
 * @author Sukesh Ashok Kumar
 *
 * This example demonstrates how to create a regular grid pattern, fundamental
 * to graph paper, coordinate systems, and structured layouts. Grids help
 * visualize relationships and organize space systematically.
 *
 * **Mathematical Concepts:**
 * - Regular spacing: constant intervals between parallel lines
 * - Division: how many cells fit in the space (640/40 = 16 columns)
 * - Multiplication: spacing × n gives nth line position (40×3 = 120)
 * - Orthogonal lines: vertical and horizontal lines at right angles
 * - Coordinate system: grid creates reference framework
 * - Tessellation: repeating pattern that covers entire plane
 *
 * **In This Example:**
 * - Spacing: 40 pixels between lines
 * - Vertical lines: at x = 0, 40, 80, 120, ..., 600
 * - Horizontal lines: at y = 0, 40, 80, 120, ..., 440
 * - Grid cells: 16 columns × 12 rows = 192 squares
 * - Each cell: 40×40 pixels
 *
 * **Programming Concepts:**
 * - Nested loops for 2D iteration
 * - Loop increment by constant (x += spacing)
 * - Separating vertical and horizontal line drawing
 * - Efficient pattern generation
 * - Understanding loop step sizes
 *
 * **What you'll learn:**
 * - How to create evenly spaced patterns
 * - Drawing complete vertical and horizontal lines
 * - The relationship between spacing and grid density
 * - Why we separate vertical and horizontal line loops
 * - Creating structured coordinate systems
 * - Loop increment shortcuts (x += 40)
 *
 * **Grid Properties:**
 * - Vertical lines: constant x, varying y (parallel to y-axis)
 * - Horizontal lines: constant y, varying x (parallel to x-axis)
 * - Intersection points: form regular lattice
 * - Number of vertical lines: ⌈640/40⌉ = 16 lines
 * - Number of horizontal lines: ⌈480/40⌉ = 12 lines
 *
 * **Algorithm:**
 * 1. Draw all vertical lines first
 *    - For each x-position (0, 40, 80, ...)
 *    - Draw from top to bottom (y: 0 → 480)
 * 2. Draw all horizontal lines
 *    - For each y-position (0, 40, 80, ...)
 *    - Draw from left to right (x: 0 → 640)
 *
 * **Applications:**
 * - Graph paper for plotting functions
 * - Game boards (chess, checkers)
 * - Pixel art and sprite sheets
 * - Architectural floor plans
 * - Data visualization backgrounds
 *
 * **Experiment Ideas:**
 * - Change spacing to 20: denser grid (more lines)
 * - Change spacing to 80: sparser grid (fewer lines)
 * - Add different colors for major/minor grid lines
 * - Create non-square grids with different horizontal/vertical spacing
 *
 * **Compile:**
 * @code
 * gcc m-square-grid.c gfx/simplegfx.c -o output/m-square-grid -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/m-square-grid
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    // Grid spacing: distance between adjacent parallel lines
    int spacing = 40;  // 40 pixels creates 16×12 grid

    // Draw all vertical lines (parallel to y-axis)
    // These lines have constant x-coordinate, varying y-coordinate
    // Loop increments x by spacing each iteration: 0, 40, 80, 120, ...
    for (int x = 0; x < 640; x += spacing)
    {
        // For each vertical line position, draw from top to bottom
        for (int y = 0; y < 480; y++)
        {
            gfx_putpixel(x, y);
        }
        // This creates one complete vertical line at x-position
        // Example: when x=80, draws line from (80,0) to (80,479)
    }

    // Draw all horizontal lines (parallel to x-axis)
    // These lines have constant y-coordinate, varying x-coordinate
    // Loop increments y by spacing each iteration: 0, 40, 80, 120, ...
    for (int y = 0; y < 480; y += spacing)
    {
        // For each horizontal line position, draw from left to right
        for (int x = 0; x < 640; x++)
        {
            gfx_putpixel(x, y);
        }
        // This creates one complete horizontal line at y-position
        // Example: when y=120, draws line from (0,120) to (639,120)
    }

    // The vertical and horizontal lines intersect to form a grid
    // Grid has 16 vertical lines and 12 horizontal lines
    // Creates 15×11 = 165 complete interior squares (plus partial edge cells)

    // Display the grid on screen
    gfx_present();

    // Wait 3 seconds to observe the grid pattern
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
