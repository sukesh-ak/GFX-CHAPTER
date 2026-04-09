/**
 * @file m-sine-wave.c
 * @brief Introduction to trigonometry through sine wave visualization
 * @author Sukesh Ashok Kumar
 *
 * This example visualizes the sine function, one of the most important functions
 * in mathematics. Sine waves appear in sound, light, ocean waves, alternating
 * current, and countless natural phenomena.
 *
 * **Mathematical Concepts:**
 * - Sine function: y = A·sin(B·x + C) + D (general form)
 * - Amplitude (A): maximum displacement from center (wave height)
 * - Frequency (B): how many cycles per unit distance
 * - Period: 2π/B (length of one complete wave cycle)
 * - Phase shift (C): horizontal shift left/right
 * - Vertical shift (D): moves entire wave up/down
 * - Radians: angular measure where 2π radians = 360 degrees
 * - Range: sin(x) always stays between -1 and +1
 *
 * **In This Example:**
 * - A = 100: wave oscillates 100 pixels above and below center
 * - B = 0.02: creates about 2 complete waves across 640 pixels
 * - C = 0: no phase shift (wave starts at midpoint going up)
 * - D = 240: centers wave vertically in middle of window
 * - Period = 2π/0.02 ≈ 314 pixels per complete wave
 *
 * **Sine Wave Properties:**
 * - Periodic: pattern repeats every 2π/B units
 * - Smooth and continuous: no sharp corners
 * - Oscillates between (D-A) and (D+A)
 * - In this example: oscillates between 140 and 340
 *
 * **Programming Concepts:**
 * - Using sin() function from math.h (requires -lm flag)
 * - Floating-point arithmetic for smooth curves
 * - Combining multiplication and addition for transformations
 * - Understanding radian measure
 *
 * **What you'll learn:**
 * - How sine creates smooth, periodic oscillations
 * - The meaning of amplitude, frequency, and phase
 * - Converting between degrees and radians
 * - Why trigonometry is essential for graphics
 * - How to create wave patterns programmatically
 * - Including math library and linking with -lm
 *
 * **Understanding the Parameters:**
 * - Amplitude (A): distance from center to peak
 *   - Larger A = taller waves
 *   - A = 0 = straight horizontal line
 * - Frequency (B): how compressed/stretched waves are
 *   - Larger B = more waves (higher frequency)
 *   - Smaller B = fewer waves (lower frequency)
 * - Phase Shift (C): horizontal slide
 *   - C > 0 = shift left
 *   - C < 0 = shift right
 * - Vertical Shift (D): moves equilibrium
 *   - Larger D = wave moves up
 *   - Smaller D = wave moves down
 *
 * **Experiment Ideas:**
 * - Change amplitude to 50: smaller waves
 * - Change frequency to 0.04: double the waves
 * - Change phaseShift to π/2: shifts wave left
 * - Change verticalShift to 100: moves wave up
 *
 * **Compile:**
 * @code
 * gcc m-sine-wave.c gfx/simplegfx.c -o output/m-sine-wave -lX11 -lm
 * @endcode
 * Note: -lm links the math library for sin() function
 *
 * **Run:**
 * @code
 * ./output/m-sine-wave
 * @endcode
 */

#include "gfx/simplegfx.h"
#include <math.h>  // Required for sin() function

int main()
{
    // Initialize graphics window
    gfx_init(640, 480);

    // Sine wave parameters: y = A·sin(B·x + C) + D
    double amplitude = 100;      // A: Height of wave (peak to center)
                                 // Wave goes 100 pixels up and 100 down

    double frequency = 0.02;     // B: How many waves fit in the window
                                 // Controls wave compression/stretch
                                 // Period = 2π/0.02 ≈ 314 pixels

    double phaseShift = 0;       // C: Horizontal shift of wave
                                 // 0 means wave starts at midpoint

    int verticalShift = 240;     // D: Center line (vertical position)
                                 // 240 is middle of 480-pixel height

    // Iterate through all horizontal pixels
    for (int x = 0; x < 640; x++)
    {
        // Apply the sine function: y = A·sin(B·x + C) + D
        // sin() takes radians and returns values between -1 and +1
        // Multiplying by amplitude scales to -100 to +100
        // Adding verticalShift centers it at y=240
        int y = amplitude * sin(frequency * x + phaseShift) + verticalShift;

        // Example calculations:
        // At x=0:   y = 100·sin(0) + 240 = 0 + 240 = 240 (center)
        // At x=79:  y = 100·sin(1.58) + 240 ≈ 100·1 + 240 = 340 (peak)
        // At x=157: y = 100·sin(3.14) + 240 ≈ 100·0 + 240 = 240 (center)
        // At x=236: y = 100·sin(4.71) + 240 ≈ 100·(-1) + 240 = 140 (trough)

        gfx_putpixel(x, y);
    }
    // This creates a smooth, oscillating wave pattern

    // Display the sine wave on screen
    gfx_present();

    // Wait 3 seconds to observe the wave
    gfx_delay(3000);

    // Clean up and close the window
    gfx_close();

    return 0;
}
