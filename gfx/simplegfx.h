/**
 * @file simplegfx.h
 * @brief Simple cross-platform graphics library for C programming education
 * @author Sukesh Ashok Kumar
 * @version 1.0
 *
 * A beginner-friendly graphics library that works on Windows (GDI) and Linux (X11).
 * Provides basic drawing primitives for learning C programming with visual feedback.
 */

#pragma once

#define GFX_VERSION "1.0" /**< Library version string */

/**
 * @brief Initialize the graphics window with specified dimensions
 *
 * Creates a graphics window where you can draw shapes and pixels.
 * Must be called before any other graphics functions.
 *
 * @param width Window width in pixels
 * @param height Window height in pixels
 * @return 0 on success, -1 on failure (display unavailable, etc.)
 *
 * @code
 * if (gfx_init(640, 480) != 0) {
 *     return 1; // Failed to create window
 * }
 * @endcode
 */
int gfx_init(int width, int height);

/**
 * @brief Clear the entire graphics window to white
 *
 * Erases everything on the screen and fills it with white color.
 */
void gfx_clear();

/** @name Pixel Operations
 * Functions for drawing individual pixels
 * @{
 */

/**
 * @brief Draw a single black pixel at the specified coordinates
 *
 * @param x X-coordinate of the pixel (0 = left edge)
 * @param y Y-coordinate of the pixel (0 = top edge)
 *
 * @code
 * gfx_putpixel(100, 50); // Draw black pixel at (100, 50)
 * @endcode
 */
void gfx_putpixel(int x, int y);

/**
 * @brief Draw a single pixel with custom RGB color
 *
 * Allows you to specify any color using Red, Green, Blue components.
 * Each component ranges from 0 (none) to 255 (full intensity).
 *
 * @param x X-coordinate of the pixel
 * @param y Y-coordinate of the pixel
 * @param r Red component (0-255)
 * @param g Green component (0-255)
 * @param b Blue component (0-255)
 *
 * @code
 * gfx_putpixel_color(100, 50, 255, 0, 0);    // Red pixel
 * gfx_putpixel_color(100, 51, 0, 255, 0);    // Green pixel
 * gfx_putpixel_color(100, 52, 0, 0, 255);    // Blue pixel
 * @endcode
 */
void gfx_putpixel_color(int x, int y, unsigned char r,
                        unsigned char g,
                        unsigned char b);

/** @} */ // end of Pixel Operations

/** @name Geometry Functions
 * Functions for drawing basic shapes
 * @{
 */

/**
 * @brief Draw a line between two points
 *
 * Draws a straight line connecting point (x1, y1) to point (x2, y2).
 *
 * @param x1 X-coordinate of the start point
 * @param y1 Y-coordinate of the start point
 * @param x2 X-coordinate of the end point
 * @param y2 Y-coordinate of the end point
 *
 * @code
 * gfx_line(0, 0, 100, 100); // Diagonal line
 * @endcode
 */
void gfx_line(int x1, int y1, int x2, int y2);

/**
 * @brief Draw a rectangle outline
 *
 * Draws only the border of a rectangle, not filled.
 *
 * @param x X-coordinate of the top-left corner
 * @param y Y-coordinate of the top-left corner
 * @param w Width of the rectangle in pixels
 * @param h Height of the rectangle in pixels
 *
 * @code
 * gfx_rect(50, 50, 200, 100); // 200x100 rectangle at (50, 50)
 * @endcode
 */
void gfx_rect(int x, int y, int w, int h);

/**
 * @brief Draw a circle outline
 *
 * Draws only the border of a circle, not filled.
 *
 * @param cx X-coordinate of the circle center
 * @param cy Y-coordinate of the circle center
 * @param r Radius of the circle in pixels
 *
 * @code
 * gfx_circle(320, 240, 100); // Circle at center with radius 100
 * @endcode
 */
void gfx_circle(int cx, int cy, int r);

/** @} */ // end of Geometry Functions

/** @name Text Functions
 * Functions for drawing text
 * @{
 */

/**
 * @brief Draw text at the specified position
 *
 * Renders text using the default system font in black color.
 *
 * @param x X-coordinate where text starts
 * @param y Y-coordinate of the text baseline
 * @param text The null-terminated string to draw
 *
 * @code
 * gfx_drawtext(50, 50, "Hello, World!");
 * @endcode
 */
void gfx_drawtext(int x, int y, const char *text);

/** @} */ // end of Text Functions

/** @name Display Control
 * Functions for controlling the display and timing
 * @{
 */

/**
 * @brief Display all drawn graphics on the screen
 *
 * Call this after drawing operations to make them visible.
 * This updates the window with everything you've drawn since the last present.
 *
 * @code
 * gfx_circle(100, 100, 50);
 * gfx_present(); // Now the circle appears on screen
 * @endcode
 */
void gfx_present();

/**
 * @brief Pause program execution for specified milliseconds
 *
 * Useful for keeping the window open or creating animations.
 *
 * @param ms Delay duration in milliseconds (1000 ms = 1 second)
 *
 * @code
 * gfx_delay(3000); // Wait 3 seconds
 * @endcode
 */
void gfx_delay(int ms);

/**
 * @brief Close the graphics window and free resources
 *
 * Call this before your program exits to properly clean up.
 * Should be the last graphics function you call.
 *
 * @code
 * gfx_close();
 * return 0;
 * @endcode
 */
void gfx_close();

/** @} */ // end of Display Control
