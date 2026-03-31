/**
 * @file m-star.c
 * @brief Creating star shapes using polar coordinates and trigonometry
 * @author Sukesh Ashok Kumar
 *
 * This example demonstrates how to create a perfect star by combining polar
 * coordinates, trigonometry, and symmetry. Stars are excellent for learning
 * angle division, coordinate conversion, and line drawing algorithms.
 *
 * **Mathematical Concepts:**
 * - Polar coordinates: (radius, angle) instead of (x, y)
 * - Angle division: 360°/n creates n evenly-spaced points
 * - Conversion: x = r·cos(θ), y = r·sin(θ) (polar to Cartesian)
 * - Radians: 2π radians = 360°, π/5 radians = 36°
 * - Rotational symmetry: star has 5-fold rotational symmetry
 * - Alternating pattern: outer points alternate with inner points
 *
 * **In This Example:**
 * - 5-pointed star (classic pentagram shape)
 * - Outer radius: 150 pixels (tips of star)
 * - Inner radius: 60 pixels (indentations between tips)
 * - Total vertices: 10 (5 outer + 5 inner, alternating)
 * - Angular spacing: π/5 radians = 36° between consecutive vertices
 *
 * **Star Construction Algorithm:**
 * 1. Place points on two concentric circles (outer and inner)
 * 2. Alternate between outer and inner radius
 * 3. Evenly distribute 10 points around the circles
 * 4. Connect consecutive points with straight lines
 * 5. This creates the characteristic star shape
 *
 * **Programming Concepts:**
 * - Polar to Cartesian coordinate conversion
 * - Modulo operator (%) for alternating patterns
 * - Ternary operator: condition ? valueIfTrue : valueIfFalse
 * - Line drawing using linear interpolation
 * - abs() function from stdlib.h
 * - Using define for constants (PI)
 *
 * **What you'll learn:**
 * - How to work with polar coordinates in graphics
 * - Converting between coordinate systems
 * - Creating symmetric shapes using trigonometry
 * - The relationship between angles and circle division
 * - Drawing lines by interpolating between endpoints
 * - Using modulo for alternating patterns
 * - Why polar coordinates simplify rotational patterns
 *
 * **Polar Coordinates Explained:**
 * Instead of (x,y) position, use (radius, angle):
 * - Radius: distance from center
 * - Angle: direction from center (measured from right, counterclockwise)
 * - To plot: x = centerX + radius·cos(angle)
 *          y = centerY + radius·sin(angle)
 *
 * **Line Drawing Algorithm:**
 * To draw line from (x1,y1) to (x2,y2):
 * 1. Calculate differences: dx = x2-x1, dy = y2-y1
 * 2. Determine steps: max of |dx| or |dy|
 * 3. For each step, interpolate: x = x1 + dx·step/steps
 * 4. This ensures continuous line without gaps
 *
 * **Experiment Ideas:**
 * - Change points to 6: creates 6-pointed star (Star of David)
 * - Change points to 8: creates 8-pointed star
 * - Adjust innerRadius to 100: changes star sharpness
 * - Try innerRadius = outerRadius: creates regular polygon
 *
 * **Compile:**
 * @code
 * gcc m-star.c gfx/simplegfx.c -o output/m-star -lX11 -lm
 * @endcode
 * Note: -lm links the math library for cos() and sin() functions
 *
 * **Run:**
 * @code
 * ./output/m-star
 * @endcode
 */

#include "gfx/simplegfx.h"
#include <math.h>    // Required for cos() and sin() functions
#include <stdlib.h>  // Required for abs() function

#define PI 3.14159265359  // Mathematical constant π

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    // Star parameters
    int centerX = 320;       // Center X-coordinate
    int centerY = 240;       // Center Y-coordinate
    int outerRadius = 150;   // Distance from center to star tips
    int innerRadius = 60;    // Distance from center to inner vertices
    int points = 5;          // Number of points (tips) on the star

    // Generate star by connecting vertices on two concentric circles
    // Total vertices = points × 2 (alternating outer and inner)
    // For 5-pointed star: 10 vertices total
    for (int i = 0; i < points * 2; i++)
    {
        // Alternate between outer and inner radius using modulo
        // Even indices (0,2,4,6,8): outer radius (star tips)
        // Odd indices (1,3,5,7,9): inner radius (indentations)
        int radius = (i % 2 == 0) ? outerRadius : innerRadius;

        // Calculate angle for this vertex
        // Divide circle into (points × 2) equal sectors
        // For 5-pointed star: 10 sectors, each π/5 radians (36°) apart
        double angle = i * PI / points;

        // Convert from polar (radius, angle) to Cartesian (x, y)
        // cos(angle) gives horizontal component (-1 to +1)
        // sin(angle) gives vertical component (-1 to +1)
        // Multiply by radius to scale, add center to translate
        int x1 = centerX + radius * cos(angle);
        int y1 = centerY + radius * sin(angle);

        // Calculate next vertex to draw line to
        // Determine next radius (alternates with current)
        int nextRadius = ((i + 1) % 2 == 0) ? outerRadius : innerRadius;

        // Calculate next angle
        double nextAngle = (i + 1) * PI / points;

        // Convert next vertex to Cartesian coordinates
        int x2 = centerX + nextRadius * cos(nextAngle);
        int y2 = centerY + nextRadius * sin(nextAngle);

        // Draw line from current vertex to next vertex
        // Calculate differences for interpolation
        int dx = x2 - x1;  // Horizontal distance
        int dy = y2 - y1;  // Vertical distance

        // Determine number of steps for smooth line
        // Use maximum of |dx| or |dy| to avoid gaps
        int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

        // Linear interpolation: draw pixel at each step
        for (int j = 0; j <= steps; j++)
        {
            // Calculate intermediate point along the line
            // j/steps represents fraction of distance from start to end
            int x = x1 + (dx * j) / steps;
            int y = y1 + (dy * j) / steps;
            gfx_putpixel(x, y);
        }
    }
    // After all iterations, we've drawn 10 line segments forming the star

    // Display the star on screen
    gfx_present();

    // Wait 3 seconds to observe the star
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
