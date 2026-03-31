/**
 * @file m-spiral-rgb.c
 * @brief Creating mesmerizing spiral patterns with dynamic RGB color gradients
 * @author Sukesh Ashok Kumar
 *
 * This advanced example combines multiple concepts: polar coordinates, trigonometry,
 * color gradients, and parametric drawing to create a beautiful filled circular
 * spiral with smoothly transitioning colors. It demonstrates how mathematics and
 * art merge in computer graphics.
 *
 * **Mathematical Concepts:**
 * - Parametric circle equation: x = r·sin(θ), y = r·cos(θ)
 * - Radius variation: drawing concentric circles with decreasing radii
 * - Angular resolution: more points needed for larger circles (proportional spacing)
 * - Color gradients: mathematical functions mapping radius to RGB values
 * - Trigonometric oscillation: sin() creates wave pattern for green channel
 * - Linear interpolation: smooth color transitions
 *
 * **In This Example:**
 * - Maximum radius: 150 pixels (outer edge)
 * - Minimum radius: 1 pixel (center point)
 * - Total circles drawn: 150 (one for each radius)
 * - Color mapping:
 *   - Red: proportional to radius (bright outside, dark inside)
 *   - Green: oscillates with sine wave (creates banding pattern)
 *   - Blue: inverse of radius (dark outside, bright inside)
 *
 * **Programming Concepts:**
 * - Nested loops: outer for radius, inner for angle
 * - Dynamic angle step calculation (adaptive resolution)
 * - Color calculation using mathematical formulas
 * - Typecasting to unsigned char for RGB values
 * - Trigonometric functions for circular motion
 * - Using define for mathematical constants
 *
 * **What you'll learn:**
 * - How to create filled circles by drawing concentric outlines
 * - Adaptive point density (more points for larger circles)
 * - Creating complex color gradients with math functions
 * - Combining multiple color channels for rich effects
 * - Why polar coordinates excel for circular patterns
 * - The relationship between radius and color
 * - Using sine waves for oscillating color patterns
 *
 * **Color Gradient Formulas:**
 * - Red channel: 255 × r/max_r
 *   → Linearly decreases from 255 (outside) to 0 (center)
 * - Green channel: 128 + 127 × sin(r × π/30)
 *   → Oscillates between 1 and 255, creating colored bands
 *   → Period ≈ 60 pixels (one complete wave every 60 radius units)
 * - Blue channel: 255 - 255 × r/max_r
 *   → Linearly increases from 0 (outside) to 255 (center)
 *   → Inverse of red channel
 *
 * **Adaptive Angular Resolution:**
 * - angle_step = 2π / (6×r + 10)
 * - Larger circles (r=150): smaller steps, more points (≈910 points)
 * - Smaller circles (r=10): larger steps, fewer points (≈70 points)
 * - This ensures smooth curves at all radii without overdrawing center
 *
 * **Visual Effect:**
 * Creates a filled circle with radial color gradient (center to edge) combined
 * with concentric colored bands (from oscillating green channel). The result
 * is a vibrant, hypnotic spiral-like pattern.
 *
 * **Experiment Ideas:**
 * - Change red formula to create different gradients
 * - Modify green oscillation frequency (change PI/30 to PI/20)
 * - Add rotation: angle + offset_angle where offset varies with radius
 * - Create actual spiral: angle + radius * 0.1
 *
 * **Compile:**
 * @code
 * gcc m-spiral-rgb.c gfx/simplegfx.c -o output/m-spiral-rgb -lX11 -lm
 * @endcode
 * Note: -lm links the math library for sin(), cos() functions
 *
 * **Run:**
 * @code
 * ./output/m-spiral-rgb
 * @endcode
 */

#include "gfx/simplegfx.h"
#include <math.h>  // Required for sin(), cos() functions

#define PI 3.14159265359  // Mathematical constant π

int main()
{
    // Circle parameters
    int center_x = 320;    // Center X-coordinate (middle of 640-width window)
    int center_y = 240;    // Center Y-coordinate (middle of 480-height window)
    int max_radius = 150;  // Maximum radius (outer boundary of pattern)

    // Initialize graphics window with error checking
    if (gfx_init(640, 480) != 0)
        return 1;

    // Clear the screen to start with blank canvas
    gfx_clear();

    // Draw filled circle using concentric circle technique
    // Start from outside (max_radius) and work inward to center (radius=1)
    // Each iteration draws one circular outline at specific radius
    for (int current_radius = max_radius; current_radius > 0; current_radius -= 1)
    {
        // Calculate RGB color values based on current radius
        // All formulas map radius to color range [0, 255]

        // Red channel: proportional to radius
        // Outer circles (r=150): red = 255 (maximum red)
        // Inner circles (r=0): red = 0 (no red)
        unsigned char red = (unsigned char)(255 * current_radius / max_radius);

        // Green channel: oscillating pattern using sine wave
        // sin() output ranges [-1, +1]
        // Scale to [0, 255]: multiply by 127 and add 128
        // Period: 2π/(π/30) = 60 pixels per complete wave
        // Creates concentric colored bands (light and dark green rings)
        unsigned char green = (unsigned char)(128 + 127 * sin(current_radius * PI / 30));

        // Blue channel: inverse of radius (opposite of red)
        // Outer circles (r=150): blue = 0 (no blue)
        // Inner circles (r=0): blue = 255 (maximum blue)
        // This creates red-to-blue gradient from edge to center
        unsigned char blue = (unsigned char)(255 - 255 * current_radius / max_radius);

        // Draw circle at current radius using parametric equation
        // Calculate adaptive angular step size
        // Larger circles need more points for smooth appearance
        // Formula ensures density: more points for bigger circles
        double angle_step = 2 * PI / (6 * current_radius + 10);

        // Iterate around the circle (0 to 2π radians = 0° to 360°)
        for (double angle = 0; angle < 2 * PI; angle += angle_step)
        {
            // Convert polar coordinates (radius, angle) to Cartesian (x, y)
            // Using parametric circle equations:
            // x = center_x + radius × sin(angle)
            // y = center_y + radius × cos(angle)
            int x = center_x + (int)(current_radius * sin(angle));
            int y = center_y + (int)(current_radius * cos(angle));

            // Draw pixel at calculated position with calculated RGB color
            gfx_putpixel_color(x, y, red, green, blue);
        }
    }
    // After all iterations, we've drawn 150 concentric circles,
    // creating a completely filled circular region with gradient colors

    // Display the complete pattern on screen
    gfx_present();

    // Wait 4 seconds to admire the colorful spiral pattern
    gfx_delay(4000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
