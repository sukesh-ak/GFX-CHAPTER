/**
 * @file circle-rgb.c
 * @brief Advanced example demonstrating pixel-level RGB color manipulation
 * @author Sukesh Ashok Kumar
 *
 * This example creates a beautiful filled circle with dynamic RGB color gradients.
 * Unlike basic shape drawing, this demonstrates pixel-by-pixel color control,
 * combining geometric calculations with color mathematics.
 *
 * **Mathematical Concepts:**
 * - Distance formula: dist² = (x - cx)² + (y - cy)²
 * - Circle equation: x² + y² ≤ r² (filled circle)
 * - Normalized coordinates for color mapping
 * - Linear interpolation for gradients
 *
 * **Programming Concepts:**
 * - Nested loops for 2D iteration
 * - Integer distance calculation (avoiding sqrt for performance)
 * - RGB color components (0-255 range)
 * - Typecasting to unsigned char
 * - Gradient calculations using position
 *
 * **What you'll learn:**
 * - How to check if a point is inside a circle
 * - Creating color gradients based on position
 * - Efficient distance calculation without square root
 * - RGB color theory and mixing
 * - Using gfx_putpixel_color() for custom colors
 * - Bounding box optimization (only checking pixels near circle)
 *
 * **Color Gradient Explanation:**
 * - Red: varies from left to right (horizontal gradient)
 * - Green: varies from top to bottom (vertical gradient)
 * - Blue: varies by distance from center (radial gradient)
 *
 * **Compile:**
 * @code
 * gcc circle-rgb.c gfx/simplegfx.c -o output/circle-rgb -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/circle-rgb
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Circle parameters - center position and radius
    int cx = 320;  // Center X coordinate (middle of 640-width window)
    int cy = 240;  // Center Y coordinate (middle of 480-height window)
    int r = 150;   // Radius of the circle in pixels

    // Variables for iteration and calculations
    int x, y;      // Current pixel coordinates
    int dx, dy;    // Delta (distance) from center
    int dist2;     // Squared distance from center (avoiding expensive sqrt)

    // Initialize graphics window and check for errors
    if (gfx_init(640, 480) != 0)
        return 1;

    // Iterate through a bounding box around the circle
    // This is more efficient than checking every pixel in the window
    for (y = cy - r; y <= cy + r; y++)
    {
        for (x = cx - r; x <= cx + r; x++)
        {
            // Calculate distance components from center
            dx = x - cx;  // Horizontal distance from center
            dy = y - cy;  // Vertical distance from center

            // Calculate squared distance using Pythagorean theorem
            // We use dist² instead of dist to avoid expensive sqrt() call
            dist2 = dx * dx + dy * dy;

            // Check if point is inside the circle: dist² ≤ r²
            if (dist2 <= r * r)
            {
                // Create distance-based RGB gradient

                // Red channel: horizontal gradient (0 at left edge, 255 at right edge)
                // Map dx from [-r, r] to [0, 255]
                unsigned char red = (unsigned char)((dx + r) * 255 / (2 * r));

                // Green channel: vertical gradient (0 at top edge, 255 at bottom edge)
                // Map dy from [-r, r] to [0, 255]
                unsigned char green = (unsigned char)((dy + r) * 255 / (2 * r));

                // Blue channel: radial gradient (255 at center, 0 at edge)
                // Map dist² from [0, r²] to [255, 0]
                unsigned char blue = (unsigned char)(255 - (dist2 * 255) / (r * r));

                // Draw the pixel with calculated RGB color
                gfx_putpixel_color(x, y, red, green, blue);
            }
        }
    }

    // Display the complete image to screen
    gfx_present();

    // Wait 4 seconds to view the colorful circle
    gfx_delay(4000);

    // Clean up and close the graphics window
    gfx_close();
    return 0;
}
