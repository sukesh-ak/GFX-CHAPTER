/**
 * @file simple.c
 * @brief Basic example demonstrating text and circle drawing
 * @author Sukesh Ashok Kumar
 *
 * This is the simplest example to get started with the SimpleGFX library.
 * It demonstrates the basic structure of a graphics program:
 * 1. Initialize the graphics window
 * 2. Draw some graphics (text and shapes)
 * 3. Present the result to the screen
 * 4. Wait for user to view
 * 5. Clean up and exit
 *
 * **What you'll learn:**
 * - How to create a graphics window with gfx_init()
 * - How to draw text with gfx_drawtext()
 * - How to draw a circle outline with gfx_circle()
 * - The importance of gfx_present() to display your drawings
 * - How to add delays with gfx_delay()
 * - Proper cleanup with gfx_close()
 *
 * **Compile:**
 * @code
 * gcc simple.c gfx/simplegfx.c -o output/simple -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/simple
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Step 1: Initialize graphics window with 640x480 dimensions
    // This creates a window where we can draw
    gfx_init(640, 480);

    // Step 2: Draw text at position (50, 50)
    // Coordinates start from top-left corner (0, 0)
    gfx_drawtext(50, 50, "Hello, World!");

    // Step 3: Draw a circle outline
    // Parameters: center_x=320, center_y=240, radius=100
    // This draws a circle in the center of our 640x480 window
    gfx_circle(320, 240, 100);

    // Step 4: Present everything to the screen
    // Nothing appears until you call gfx_present()!
    gfx_present();

    // Step 5: Wait for 3 seconds (3000 milliseconds)
    // This keeps the window open so you can see the result
    gfx_delay(3000);

    // Step 6: Clean up and close the window
    // Always call this before exiting
    gfx_close();

    return 0;
}
