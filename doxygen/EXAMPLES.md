# Example Programs

The SimpleGFX library includes comprehensive example programs organized by difficulty and topic. Each example is fully documented with mathematical concepts, programming techniques, and step-by-step explanations.

## Getting Started Examples

Start here if you're new to graphics programming:

- @ref simple.c - **Your First Program** - Basic window creation, text, and circle drawing
- @ref line-rgb.c - **RGB Colors** - Introduction to colored pixel drawing
- @ref circle-rgb.c - **Color Gradients** - Creating beautiful color transitions

## Mathematical Concepts

Learn mathematics through visual programming:

### Basic Geometry
- @ref m-plotting-points.c - **Cartesian Coordinates** - Understanding the X-Y plane
- @ref m-linear-equation.c - **Linear Equations** - Drawing lines with y = mx + c
- @ref m-rectangle.c - **Rectangles** - Perimeter and basic shapes
- @ref m-triangle.c - **Triangles** - Three-point geometry

### Circles and Curves
- @ref m-circle.c - **Circle Equation** - Pythagorean theorem and circles
- @ref m-ellipse.c - **Ellipses** - Parametric equations for ovals
- @ref m-parabola.c - **Parabolas** - Quadratic functions and curves

### Trigonometry
- @ref m-sine-wave.c - **Sine Waves** - Oscillations and periodic functions
- @ref m-spiral-rgb.c - **Spiral Patterns** - Polar coordinates and color gradients

### Patterns and Tessellation
- @ref m-square-grid.c - **Grid Patterns** - Creating coordinate systems
- @ref m-star.c - **Star Shapes** - Regular polygons and angles
- @ref m-hexagon.c - **Hexagons** - Six-sided regular polygons

## By Programming Concept

### Loops and Iteration
Most examples demonstrate loop usage, but these are particularly instructive:
- @ref m-square-grid.c - Nested loops for 2D patterns
- @ref circle-rgb.c - Conditional iteration within loops

### Color Manipulation
Learn RGB color theory:
- @ref line-rgb.c - Basic RGB pixel colors
- @ref circle-rgb.c - Distance-based color gradients
- @ref m-spiral-rgb.c - Complex mathematical color functions

### Mathematical Functions
Examples using math.h library:
- @ref m-sine-wave.c - Trigonometric sine function
- @ref m-spiral-rgb.c - Multiple trig functions with colors
- @ref m-circle.c - Square roots and distance formulas
- @ref m-ellipse.c - Parametric trigonometry

## Difficulty Levels

### Beginner
Start with these simple examples:
1. @ref simple.c
2. @ref m-plotting-points.c
3. @ref m-rectangle.c
4. @ref m-square-grid.c

### Intermediate
Ready for more complex concepts:
1. @ref line-rgb.c
2. @ref m-linear-equation.c
3. @ref m-circle.c
4. @ref m-sine-wave.c
5. @ref m-triangle.c

### Advanced
Challenge yourself:
1. @ref circle-rgb.c
2. @ref m-parabola.c
3. @ref m-ellipse.c
4. @ref m-star.c
5. @ref m-hexagon.c
6. @ref m-spiral-rgb.c

## Compilation Guide

All examples follow a consistent compilation pattern:

**Basic examples (no math library):**
```bash
gcc example.c gfx/simplegfx.c -o output/example -lX11
```

**Math examples (require -lm flag):**
```bash
gcc m-example.c gfx/simplegfx.c -o output/m-example -lX11 -lm
```

**Compile all at once:**
```bash
bash compile.sh
```

## Learning Path

### Week 1: Basics
1. Run and understand @ref simple.c
2. Modify colors in @ref line-rgb.c
3. Experiment with @ref m-plotting-points.c

### Week 2: Geometry
1. Study @ref m-rectangle.c and @ref m-square-grid.c
2. Learn circles with @ref m-circle.c
3. Draw triangles with @ref m-triangle.c

### Week 3: Advanced Shapes
1. Master @ref m-ellipse.c
2. Create @ref m-star.c and @ref m-hexagon.c
3. Explore @ref m-parabola.c

### Week 4: Colors and Animation Concepts
1. Understand gradients in @ref circle-rgb.c
2. Learn waves with @ref m-sine-wave.c
3. Create art with @ref m-spiral-rgb.c

## Tips for Learning

- **Read the documentation** - Each file has extensive explanations
- **Compile and run** - See the visual output before reading code
- **Experiment** - Change numbers and see what happens
- **Comment out code** - Remove parts to understand their purpose
- **Combine concepts** - Mix techniques from different examples
- **Ask "why?"** - Every line has a mathematical or programming reason

## Next Steps

After mastering these examples:
1. Create your own combinations (colored sine waves, animated spirals)
2. Add interactivity (modify for mouse/keyboard input)
3. Build small games or visualizations
4. Study computer graphics algorithms
5. Learn about animation and frame timing

---

**All example source code is available in the project root directory.**
