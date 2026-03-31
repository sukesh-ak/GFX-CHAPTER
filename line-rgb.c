/**
 * @file line-rgb.c
 * @brief Introduction to RGB color gradients using pixel drawing
 * @author Sukesh Ashok Kumar
 *
 * This simple yet powerful example demonstrates the fundamentals of RGB color theory
 * by creating a smooth color gradient along a horizontal line. Each pixel transitions
 * from pure magenta (full red + blue) to pure blue, showing how colors blend.
 *
 * **Mathematical Concepts:**
 * - Linear interpolation: smoothly transitioning between values
 * - Inverse relationships: as one value increases, another decreases
 * - Color space mapping: discrete values (0-255) for continuous colors
 *
 * **Programming Concepts:**
 * - RGB color model (Red, Green, Blue channels)
 * - Each channel ranges from 0 (none) to 255 (maximum)
 * - Coordinate offset for positioning
 * - Single loop for sequential pixel drawing
 *
 * **What you'll learn:**
 * - Understanding RGB color components
 * - How to create color gradients programmatically
 * - Using gfx_putpixel_color(x, y, r, g, b)
 * - Color mixing principles (red + blue = magenta/purple)
 * - Inverse relationships in color transitions
 *
 * **Color Gradient Breakdown:**
 * - At x=0: RGB(0, 0, 255) = Pure Blue with Red increasing
 * - At x=128: RGB(128, 0, 127) = Purple (middle blend)
 * - At x=255: RGB(255, 0, 0) = Pure Red
 * - Green channel stays at 0 throughout, creating red-to-blue transition
 *
 * **Compile:**
 * @code
 * gcc line-rgb.c gfx/simplegfx.c -o output/line-rgb -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/line-rgb
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    int x;  // Loop variable for horizontal position

    // Initialize 640x480 graphics window
    gfx_init(640, 480);

    // Draw a horizontal line with RGB gradient
    // We iterate 256 times (one for each possible color value)
    for (x = 0; x < 256; x++)
    {
        // Draw pixel at position (50+x, 200) with calculated color
        // x coordinate: 50+x places line starting at x=50
        // y coordinate: 200 keeps line at same height
        // Red channel: x (increases from 0 to 255, left to right)
        // Green channel: 0 (no green component)
        // Blue channel: 255-x (decreases from 255 to 0, creating inverse of red)
        // This creates a gradient from magenta/purple to blue
        gfx_putpixel_color(50 + x, 200, x, 0, 255 - x);
    }

    // Display the gradient line on screen
    gfx_present();

    // Wait 3 seconds to observe the color transition
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();
    return 0;
}
