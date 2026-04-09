/**
 * @file m-plotting-points.c
 * @brief Introduction to Cartesian coordinate system and point plotting
 * @author Sukesh Ashok Kumar
 *
 * This fundamental example introduces the Cartesian coordinate system (X-Y plane)
 * by plotting a grid of discrete points. It's the foundation for understanding
 * how mathematical coordinates translate to screen pixels.
 *
 * **Mathematical Concepts:**
 * - Cartesian coordinate system: X-Y plane
 * - Ordered pairs (x, y): each point has a unique position
 * - Discrete mathematics: plotting individual points vs continuous lines
 * - Grid structure: evenly spaced points in 2D space
 * - Domain and range: x ∈ [50, 200], y ∈ [50, 200]
 *
 * **Programming Concepts:**
 * - Nested for loops for 2D iteration
 * - Loop increment by steps (x += 10)
 * - Coordinate mapping: math coordinates → screen pixels
 * - Pattern generation through structured iteration
 *
 * **What you'll learn:**
 * - How Cartesian coordinates work in computer graphics
 * - Screen coordinates: origin (0,0) is top-left corner
 * - Creating regular patterns with nested loops
 * - The relationship between mathematical points and pixels
 * - Using gfx_putpixel(x, y) for point plotting
 * - Loop increment shortcuts (x += 10 means x = x + 10)
 *
 * **Grid Explanation:**
 * - Creates a 16×16 grid of points (16 columns × 16 rows)
 * - Points are spaced 10 pixels apart
 * - Covers a 150×150 pixel region
 * - Each point represents an ordered pair (x, y)
 *
 * **Visual Result:**
 * A square grid of dots demonstrating how discrete points can represent
 * the coordinate plane in computer graphics.
 *
 * **Compile:**
 * @code
 * gcc m-plotting-points.c gfx/simplegfx.c -o output/m-plotting-points -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/m-plotting-points
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Initialize graphics window with 640×480 resolution
    gfx_init(640, 480);

    int x, y;  // Variables for coordinates

    // Outer loop: iterate through x-coordinates from 50 to 200
    // Increment by 10 creates horizontal spacing between points
    for (x = 50; x <= 200; x += 10)
    {
        // Inner loop: iterate through y-coordinates from 50 to 200
        // Increment by 10 creates vertical spacing between points
        // For each x value, we plot points at multiple y values
        for (y = 50; y <= 200; y += 10)
        {
            // Plot a single pixel at coordinate (x, y)
            // This creates one point in our grid
            gfx_putpixel(x, y);
        }
    }
    // The nested loops create a grid pattern:
    // - At x=50: points at (50,50), (50,60), (50,70), ... (50,200)
    // - At x=60: points at (60,50), (60,60), (60,70), ... (60,200)
    // - Continues until x=200, creating a 16×16 grid

    // Display all plotted points on screen
    gfx_present();

    // Wait 3 seconds to observe the point grid
    gfx_delay(3000);

    // Clean up and close the graphics window
    gfx_close();

    return 0;
}
