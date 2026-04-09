/**
 * @file m-parabola.c
 * @brief Visualizing quadratic equations and parabolic curves
 * @author Sukesh Ashok Kumar
 *
 * This example demonstrates the classic U-shaped curve of a parabola, defined
 * by a quadratic equation. Parabolas appear everywhere in physics (projectile
 * motion), engineering (suspension bridges), and mathematics.
 *
 * **Mathematical Concepts:**
 * - Quadratic equation: y = ax² + bx + c (standard form)
 * - Coefficient 'a': determines width and direction (opens up if a>0, down if a<0)
 * - Coefficient 'b': controls horizontal shift/tilt
 * - Coefficient 'c': vertical shift (y-intercept)
 * - Vertex: the turning point of the parabola (minimum or maximum)
 * - Axis of symmetry: vertical line through vertex
 * - Polynomial growth: quadratic (order 2) grows faster than linear
 *
 * **In This Example:**
 * - a = 0.02 (small positive value creates wide, upward-opening parabola)
 * - b = 0 (no tilt, perfectly symmetric)
 * - c = 400 (vertex near bottom of screen, opens upward)
 * - Centered at x = 320 (middle of window)
 *
 * **Parabola Properties:**
 * - Vertex form: y = a(x - h)² + k where (h,k) is the vertex
 * - Our vertex: (320, 400) in screen coordinates
 * - Axis of symmetry: x = 320 (vertical line through center)
 * - Opens upward because a > 0
 *
 * **Programming Concepts:**
 * - Using floating-point (double) for coefficient precision
 * - Coordinate transformation (centering)
 * - Boundary checking to prevent drawing outside window
 * - Mixed integer and floating-point arithmetic
 * - Quadratic growth: output changes faster as x increases
 *
 * **What you'll learn:**
 * - How quadratic equations create curved shapes
 * - The effect of coefficients a, b, c on parabola shape
 * - Why parabolas are symmetric
 * - Converting continuous functions to discrete pixels
 * - Boundary checking for valid screen coordinates
 * - The difference between linear and quadratic growth
 *
 * **The Quadratic Formula:**
 * For y = ax² + bx + c:
 * - When x = 0: y = c (y-intercept)
 * - When x increases, x² term dominates (exponential growth)
 * - Symmetric: f(h + d) = f(h - d) when b = 0
 *
 * **Experiment Ideas:**
 * - Change a to 0.01: wider parabola
 * - Change a to -0.02: opens downward
 * - Change c to 100: shifts parabola up
 * - Change b to 1: tilts the parabola
 *
 * **Compile:**
 * @code
 * gcc m-parabola.c gfx/simplegfx.c -o output/m-parabola -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/m-parabola
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    // Quadratic equation coefficients: y = ax² + bx + c
    double a = 0.02;  // Controls width and direction of parabola
                      // Positive a: opens upward (U-shape)
                      // Smaller |a|: wider parabola
                      // Larger |a|: narrower parabola

    int b = 0;        // Controls horizontal shift/tilt
                      // b=0: perfectly symmetric parabola

    int c = 400;      // Vertical shift (y-intercept)
                      // This positions the vertex near y=400

    // Iterate through all horizontal pixels
    for (int x = 0; x < 640; x++)
    {
        // Center the parabola horizontally
        // Transform x from [0,640] to [-320,320]
        // This makes the vertex appear at the center of the window
        int centered_x = x - 320;

        // Apply quadratic equation: y = ax² + bx + c
        // centered_x² creates the parabolic curve
        // Examples:
        //   When centered_x = 0 (x=320): y = 0 + 0 + 400 = 400 (vertex)
        //   When centered_x = ±100: y = 0.02×10000 + 0 + 400 = 600
        //   When centered_x = ±200: y = 0.02×40000 + 0 + 400 = 1200 (off-screen)
        int y = a * centered_x * centered_x + b * centered_x + c;

        // Boundary check: only draw if y is within window bounds
        // Prevents drawing outside the visible screen area
        // y >= 0: not above top edge
        // y < 480: not below bottom edge
        if (y >= 0 && y < 480)
        {
            gfx_putpixel(x, y);
        }
    }
    // This creates a smooth parabolic curve showing quadratic growth
    // The curve is wider at the top and comes to a point at the vertex

    // Display the parabola on screen
    gfx_present();

    // Wait 3 seconds to observe the curve
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
