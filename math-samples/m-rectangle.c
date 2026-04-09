/**
 * @file m-rectangle.c
 * @brief Introduction to rectangle geometry and perimeter drawing
 * @author Sukesh Ashok Kumar
 *
 * This example demonstrates fundamental rectangle geometry by drawing its perimeter
 * (outline). It introduces the concepts of area, perimeter, and how to represent
 * 2D shapes using coordinate boundaries.
 *
 * **Mathematical Concepts:**
 * - Rectangle properties: 4 sides, 4 right angles, opposite sides equal
 * - Area = length × width (internal space)
 * - Perimeter = 2(length + width) (total boundary length)
 * - Coordinate boundaries: (x1,y1) to (x1+width, y1+height)
 * - Anchor point: top-left corner defines position
 *
 * **In This Example:**
 * - Top-left corner: (150, 100)
 * - Width: 300 pixels (horizontal extent)
 * - Height: 200 pixels (vertical extent)
 * - Perimeter: 2(300 + 200) = 1000 pixels
 * - Area (not drawn, but would be): 300 × 200 = 60,000 pixels
 *
 * **Programming Concepts:**
 * - Drawing edges separately (decomposing complex shapes)
 * - Horizontal lines: constant y, varying x
 * - Vertical lines: constant x, varying y
 * - Loop range calculation using addition
 * - Efficient drawing: only perimeter, not filled
 *
 * **What you'll learn:**
 * - How rectangles are defined by corner point and dimensions
 * - Drawing horizontal vs vertical lines
 * - The difference between filled shapes and outlines
 * - Coordinate arithmetic (adding width/height to position)
 * - Separating concerns: horizontal edges vs vertical edges
 * - Efficient algorithms (1000 pixels vs 60,000 for filled)
 *
 * **Drawing Strategy:**
 * 1. Draw top edge: from (x1, y1) to (x1+width, y1)
 * 2. Draw bottom edge: from (x1, y1+height) to (x1+width, y1+height)
 * 3. Draw left edge: from (x1, y1) to (x1, y1+height)
 * 4. Draw right edge: from (x1+width, y1) to (x1+width, y1+height)
 *
 * **Visual Result:**
 * A rectangular outline centered in the window, showing the four edges
 * that define the boundary of a rectangle.
 *
 * **Compile:**
 * @code
 * gcc m-rectangle.c gfx/simplegfx.c -o output/m-rectangle -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/m-rectangle
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    // Rectangle definition using top-left corner and dimensions
    int x1 = 150;     // Top-left X coordinate
    int y1 = 100;     // Top-left Y coordinate
    int width = 300;  // Horizontal extent (length)
    int height = 200; // Vertical extent

    // Draw horizontal edges (top and bottom)
    // Both have varying x but constant y
    for (int x = x1; x <= x1 + width; x++)
    {
        // Top edge: all points at y = y1
        // Goes from (150, 100) to (450, 100)
        gfx_putpixel(x, y1);

        // Bottom edge: all points at y = y1 + height
        // Goes from (150, 300) to (450, 300)
        gfx_putpixel(x, y1 + height);
    }

    // Draw vertical edges (left and right)
    // Both have constant x but varying y
    for (int y = y1; y <= y1 + height; y++)
    {
        // Left edge: all points at x = x1
        // Goes from (150, 100) to (150, 300)
        gfx_putpixel(x1, y);

        // Right edge: all points at x = x1 + width
        // Goes from (450, 100) to (450, 300)
        gfx_putpixel(x1 + width, y);
    }

    // The four edges connect to form a complete rectangle
    // Corners are at:
    //   Top-left: (150, 100)
    //   Top-right: (450, 100)
    //   Bottom-left: (150, 300)
    //   Bottom-right: (450, 300)

    // Display the rectangle outline on screen
    gfx_present();

    // Wait 3 seconds to observe the rectangle
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
