/**
 * @file m-hexagon.c
 * @brief Drawing regular polygons using polar coordinates and angle division
 * @author Sukesh Ashok Kumar
 *
 * This example demonstrates how to create a regular hexagon (6-sided polygon)
 * by placing vertices evenly around a circle. Hexagons appear in nature
 * (honeycombs, snowflakes), engineering (bolt heads), and design (tiles).
 *
 * **Mathematical Concepts:**
 * - Regular polygon: all sides equal length, all angles equal measure
 * - Vertices on a circle: all vertices equidistant from center
 * - Central angle: 360°/n = 60° for hexagon (n=6)
 * - Interior angle: (n-2)×180°/n = (6-2)×180°/6 = 120°
 * - Exterior angle: 360°/n = 360°/6 = 60°
 * - Sum of interior angles: (n-2)×180° = 4×180° = 720°
 * - Angle in radians: 2π/n = 2π/6 = π/3 ≈ 1.047 radians
 *
 * **Hexagon Properties:**
 * - 6 vertices, 6 sides, 6 angles
 * - Each interior angle: 120°
 * - 6-fold rotational symmetry
 * - Tessellates perfectly (tiles plane without gaps)
 * - Found in honeycombs (optimal space-filling structure)
 *
 * **Programming Concepts:**
 * - Regular polygon generation algorithm
 * - Polar to Cartesian coordinate conversion
 * - Circle division into equal sectors
 * - Modular arithmetic for wrapping (connecting last to first)
 * - Line drawing using linear interpolation
 *
 * **What you'll learn:**
 * - How to create any regular polygon (change 'sides' variable)
 * - The relationship between circles and polygons
 * - Dividing a circle into equal angular segments
 * - Converting angular positions to screen coordinates
 * - Drawing closed shapes by connecting vertices
 * - Why regular polygons have vertices on a circle
 *
 * **Regular Polygon Algorithm:**
 * 1. Choose number of sides (n)
 * 2. Calculate angular spacing: 2π/n
 * 3. For each vertex i (0 to n-1):
 *    - Calculate angle: i × 2π/n
 *    - Convert to coordinates: x = r·cos(angle), y = r·sin(angle)
 *    - Draw line from current vertex to next vertex
 * 4. Last line connects back to first vertex (closing the shape)
 *
 * **Why This Works:**
 * - Evenly spacing n points around a circle
 * - Connecting consecutive points with straight lines
 * - Creates polygon inscribed in circle
 * - All sides automatically equal length (chords of equal arcs)
 *
 * **Experiment Ideas:**
 * - Change sides to 3: creates equilateral triangle
 * - Change sides to 4: creates square
 * - Change sides to 5: creates pentagon
 * - Change sides to 8: creates octagon
 * - Change sides to 20: approximates circle
 *
 * **Compile:**
 * @code
 * gcc m-hexagon.c gfx/simplegfx.c -o output/m-hexagon -lX11 -lm
 * @endcode
 * Note: -lm links the math library for cos() and sin() functions
 *
 * **Run:**
 * @code
 * ./output/m-hexagon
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

    // Hexagon parameters
    int centerX = 320;  // Center X-coordinate
    int centerY = 240;  // Center Y-coordinate
    int radius = 150;   // Distance from center to each vertex
    int sides = 6;      // Number of sides (hexagon = 6)

    // Draw hexagon by connecting vertices placed on a circle
    // Loop through each side of the polygon
    for (int i = 0; i < sides; i++)
    {
        // Calculate angle for current vertex
        // Divide full circle (2π radians) by number of sides
        // For hexagon: 2π/6 = π/3 radians = 60° between vertices
        // Vertex positions: 0°, 60°, 120°, 180°, 240°, 300°
        double angle1 = 2 * PI * i / sides;

        // Convert polar coordinates (radius, angle) to Cartesian (x, y)
        // x = centerX + radius × cos(angle)
        // y = centerY + radius × sin(angle)
        int x1 = centerX + radius * cos(angle1);
        int y1 = centerY + radius * sin(angle1);

        // Calculate angle for next vertex
        // When i=5 (last vertex), (i+1)=6, which wraps around to connect
        // back to first vertex at angle 0, closing the hexagon
        double angle2 = 2 * PI * (i + 1) / sides;

        // Convert next vertex to Cartesian coordinates
        int x2 = centerX + radius * cos(angle2);
        int y2 = centerY + radius * sin(angle2);

        // Draw line segment from current vertex to next vertex
        // This is the same line-drawing algorithm used in other examples

        // Calculate differences for line interpolation
        int dx = x2 - x1;  // Horizontal distance
        int dy = y2 - y1;  // Vertical distance

        // Determine number of steps for smooth line
        // Use maximum of |dx| or |dy| to ensure no gaps
        int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

        // Linear interpolation to draw the line
        for (int j = 0; j <= steps; j++)
        {
            // Calculate intermediate point along the line
            // j ranges from 0 to steps, creating smooth transition
            int x = x1 + (dx * j) / steps;
            int y = y1 + (dy * j) / steps;
            gfx_putpixel(x, y);
        }
    }
    // After loop completes, all 6 sides are drawn, forming complete hexagon

    // Display the hexagon on screen
    gfx_present();

    // Wait 3 seconds to observe the hexagon
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
