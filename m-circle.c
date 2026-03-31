/**
 * @file m-circle.c
 * @brief Demonstrating the Pythagorean theorem through circle drawing
 * @author Sukesh Ashok Kumar
 *
 * This example visualizes one of the most famous theorems in mathematics - the
 * Pythagorean theorem - by using it to draw a perfect circle. A circle is simply
 * the set of all points at a fixed distance (radius) from a center point.
 *
 * **Mathematical Concepts:**
 * - Circle equation: x² + y² = r²
 * - Pythagorean theorem: a² + b² = c²
 * - Distance formula: d = √(x² + y²)
 * - Radius: constant distance from center to any point on circle
 * - Center point: (centerX, centerY)
 * - Cartesian to polar relationship
 *
 * **Mathematical Derivation:**
 * For a circle centered at origin with radius r:
 * - Any point (x,y) on the circle satisfies: distance = r
 * - Distance = √(x² + y²)
 * - Therefore: √(x² + y²) = r
 * - Squaring both sides: x² + y² = r²
 *
 * **Programming Concepts:**
 * - Nested loops for 2D scanning
 * - Distance calculation using sqrt() from math.h
 * - Tolerance range for floating-point comparison
 * - Relative coordinates vs absolute screen coordinates
 * - Bounding box optimization
 *
 * **What you'll learn:**
 * - How the Pythagorean theorem defines circles
 * - Using the distance formula in graphics
 * - Why we need tolerance (±1) when comparing floating-point values
 * - Converting between relative and absolute coordinates
 * - Efficient circle drawing by limiting search space
 * - Including and linking the math library (-lm flag)
 *
 * **Algorithm Explanation:**
 * 1. Search only within a square bounding box (-radius to +radius)
 * 2. For each point (x,y), calculate distance from origin
 * 3. If distance ≈ radius (within tolerance), it's on the circle
 * 4. Translate relative coordinates to screen position
 *
 * **Why Tolerance?**
 * We check if distance is between (radius-1) and (radius+1) because:
 * - Pixels are discrete (integers), but math uses continuous (floating-point)
 * - Rounding can cause exact matches to miss
 * - Tolerance creates a thicker, more visible circle outline
 *
 * **Compile:**
 * @code
 * gcc m-circle.c gfx/simplegfx.c -o output/m-circle -lX11 -lm
 * @endcode
 * Note: -lm links the math library for sqrt() function
 *
 * **Run:**
 * @code
 * ./output/m-circle
 * @endcode
 */

#include "gfx/simplegfx.h"
#include <math.h>  // Required for sqrt() function

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    // Circle parameters
    int centerX = 320;  // Center X-coordinate (middle of 640-width window)
    int centerY = 240;  // Center Y-coordinate (middle of 480-height window)
    int radius = 100;   // Circle radius in pixels

    // Check every point in a square bounding box around the circle
    // This is more efficient than checking the entire screen
    // We use relative coordinates centered at (0,0)
    for (int x = -radius; x <= radius; x++)
    {
        for (int y = -radius; y <= radius; y++)
        {
            // Calculate distance from origin using Pythagorean theorem
            // distance = √(x² + y²)
            // This is the core formula that defines a circle
            double distance = sqrt(x * x + y * y);

            // Check if this point lies on the circle's circumference
            // We use a tolerance of ±1 pixel because:
            // 1. Pixels are discrete (integers)
            // 2. The square root produces floating-point values
            // 3. This creates a visible circle outline
            if (distance >= radius - 1 && distance <= radius + 1)
            {
                // Translate from relative coordinates (x,y) to
                // absolute screen coordinates (centerX+x, centerY+y)
                gfx_putpixel(centerX + x, centerY + y);

                // Example: if x=50, y=0, distance=50
                // Point (centerX+50, centerY+0) = (370, 240) is on the circle
            }
        }
    }
    // This creates a circle by plotting all points where
    // the distance from the center equals the radius

    // Display the circle on screen
    gfx_present();

    // Wait 3 seconds to observe the perfect circle
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
