/**
 * @file m-triangle.c
 * @brief Drawing triangles using linear interpolation between vertices
 * @author Sukesh Ashok Kumar
 *
 * This example demonstrates how to draw a triangle by connecting three points
 * (vertices) with straight lines. It introduces polygon concepts and shows how
 * to calculate points along a line using linear interpolation.
 *
 * **Mathematical Concepts:**
 * - Triangle: polygon with 3 vertices and 3 sides
 * - Vertices: corner points that define the triangle
 * - Linear interpolation: finding intermediate points between two endpoints
 * - Point-slope form: (y - y1) / (y2 - y1) = (x - x1) / (x2 - x1)
 * - Rearranged: y = y1 + (y2 - y1) × (x - x1) / (x2 - x1)
 *
 * **Triangle Properties:**
 * - Sum of interior angles = 180°
 * - 3 sides, 3 vertices, 3 angles
 * - Simplest polygon
 * - This example creates an isosceles triangle (two equal sides)
 *
 * **Programming Concepts:**
 * - Linear interpolation (lerp) for line drawing
 * - Connecting points to form polygons
 * - Forward and backward iteration (x++ vs x--)
 * - Integer division for coordinate calculation
 * - Breaking complex shapes into simple lines
 *
 * **What you'll learn:**
 * - How to define a triangle using three vertices
 * - Drawing lines by interpolating between endpoints
 * - The mathematical formula for points on a line segment
 * - Why we need different loop directions for different lines
 * - Basic polygon construction
 * - Converting mathematical concepts to pixel coordinates
 *
 * **Line Drawing Algorithm:**
 * For a line from (x1,y1) to (x2,y2):
 * - Iterate x from x1 to x2
 * - For each x, calculate y using linear interpolation
 * - Formula: y = y1 + (y2-y1) × (x-x1) / (x2-x1)
 * - This creates a straight line between the two points
 *
 * **Why Different Loop Directions?**
 * - Line 1 (top to bottom-left): x decreases (x--)
 * - Line 2 (bottom-left to bottom-right): x increases (x++)
 * - Line 3 (bottom-right to top): x decreases (x--)
 * We loop in the direction where x changes monotonically.
 *
 * **Compile:**
 * @code
 * gcc m-triangle.c gfx/simplegfx.c -o output/m-triangle -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/m-triangle
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    // Define three vertices of the triangle
    int x1 = 320, y1 = 100; // Top vertex (apex)
    int x2 = 150, y2 = 350; // Bottom-left vertex
    int x3 = 490, y3 = 350; // Bottom-right vertex

    // Side 1: Draw line from vertex 1 (top) to vertex 2 (bottom-left)
    // We iterate x from 320 down to 150 (decreasing)
    for (int x = x1; x >= x2; x--)
    {
        // Linear interpolation to find y for this x
        // Formula: y = y1 + (y2-y1) × (x-x1) / (x2-x1)
        // This calculates how far along the line we are
        int y = y1 + (y2 - y1) * (x - x1) / (x2 - x1);
        gfx_putpixel(x, y);

        // Example: at x=235 (halfway between 320 and 150)
        // y = 100 + (350-100) × (235-320) / (150-320)
        // y = 100 + 250 × (-85) / (-170) = 100 + 125 = 225
    }

    // Side 2: Draw line from vertex 2 (bottom-left) to vertex 3 (bottom-right)
    // We iterate x from 150 to 490 (increasing)
    // This is the horizontal base of the triangle
    for (int x = x2; x <= x3; x++)
    {
        // Linear interpolation for the bottom edge
        // Since y2 = y3 = 350, this creates a horizontal line
        int y = y2 + (y3 - y2) * (x - x2) / (x3 - x2);
        gfx_putpixel(x, y);

        // Since y2 = y3 = 350, we get:
        // y = 350 + 0 × (...) = 350 (constant, horizontal line)
    }

    // Side 3: Draw line from vertex 3 (bottom-right) to vertex 1 (top)
    // We iterate x from 490 down to 320 (decreasing)
    for (int x = x3; x >= x1; x--)
    {
        // Linear interpolation for the right edge
        int y = y3 + (y1 - y3) * (x - x3) / (x1 - x3);
        gfx_putpixel(x, y);

        // Example: at x=405 (halfway between 490 and 320)
        // y = 350 + (100-350) × (405-490) / (320-490)
        // y = 350 + (-250) × (-85) / (-170) = 350 - 125 = 225
    }

    // All three sides connect to form a complete triangle
    // The vertices meet perfectly at the corner points

    // Display the triangle on screen
    gfx_present();

    // Wait 3 seconds to observe the triangle
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
