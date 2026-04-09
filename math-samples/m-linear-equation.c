/**
 * @file m-linear-equation.c
 * @brief Visualizing linear equations using the slope-intercept form
 * @author Sukesh Ashok Kumar
 *
 * This example demonstrates one of the most fundamental concepts in algebra:
 * the linear equation in slope-intercept form (y = mx + c). By plotting this
 * equation pixel by pixel, students can see how slope and y-intercept work together.
 *
 * **Mathematical Concepts:**
 * - Linear equation: y = mx + c (slope-intercept form)
 * - Slope (m): rate of change, rise over run (Δy/Δx)
 * - Y-intercept (c): where line crosses y-axis (when x=0)
 * - Linear relationship: constant rate of change
 * - For every unit increase in x, y increases by m units
 *
 * **In This Example:**
 * - m = 1 (slope of 1 means 45-degree angle, rise = run)
 * - c = 50 (line crosses y-axis at y=50)
 * - Equation: y = 1×x + 50, simplified to y = x + 50
 *
 * **Programming Concepts:**
 * - Translating mathematical formulas to code
 * - Loop iteration over domain (x values)
 * - Calculating dependent variable (y) from independent variable (x)
 * - Coordinate transformation (offsetting x by 50 for visibility)
 *
 * **What you'll learn:**
 * - How slope-intercept form creates a straight line
 * - Why slope determines the angle of the line
 * - How y-intercept positions the line vertically
 * - Visualizing algebraic equations geometrically
 * - The relationship between math formulas and graphics
 * - How to plot continuous mathematical functions
 *
 * **Experiment Ideas:**
 * - Change m to 2: steeper line (rises faster)
 * - Change m to 0.5: gentler slope
 * - Change m to -1: line going down (negative slope)
 * - Change c to 100: shifts line up
 * - Change c to 0: line passes through origin
 *
 * **Compile:**
 * @code
 * gcc m-linear-equation.c gfx/simplegfx.c -o output/m-linear-equation -lX11
 * @endcode
 *
 * **Run:**
 * @code
 * ./output/m-linear-equation
 * @endcode
 */

#include "gfx/simplegfx.h"

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    int x;      // Independent variable (input)
    int m = 1;  // Slope: how steep the line is (rise/run)
                // m=1 means for every 1 pixel right, go 1 pixel down
    int c = 50; // Y-intercept: where line crosses y-axis
                // When x=0, y=50

    // Iterate through x values from 0 to 199 (200 points)
    for (x = 0; x < 200; x++)
    {
        // Apply the linear equation: y = mx + c
        // This calculates the y-coordinate for each x
        int y = m * x + c;

        // Plot the point at (x+50, y)
        // We add 50 to x to offset the line from the left edge
        // This makes the line more visible in the window
        gfx_putpixel(x + 50, y);

        // Example values:
        // When x=0:   y = 1×0 + 50 = 50   → point at (50, 50)
        // When x=10:  y = 1×10 + 50 = 60  → point at (60, 60)
        // When x=50:  y = 1×50 + 50 = 100 → point at (100, 100)
        // The line has a constant slope of 1 (45-degree angle)
    }

    // Display the linear function on screen
    gfx_present();

    // Wait 3 seconds to observe the straight line
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
