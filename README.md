# CPU Software Renderer

A software renderer written in C. All pixels are drawn on the CPU into a
framebuffer, and SDL3 is used to display it in a window.

This README is a log of the project's progress, from the first pixels to a
3D renderer. Newest entries are at the bottom.

## Compile and run

```sh
git clone --recurse-submodules https://github.com/moononline-eng/CPU-Software-Renderer.git
cd CPU-Software-Renderer
make
make run
```

## Progress

### 1. Doom fire effect (2026-12-09)

![Doom fire effect](docs/fire.gif)

The PSX DOOM fire effect. Each pixel holds a heat value that rises, drifts
sideways and cools every frame. A 37-colour palette maps heat to colour, from
black through red to white.

### 2. Rotating point cube (2026-12-14)

![Rotating point cube](docs/cube.gif)

The first 3D test. A 9 × 9 × 9 cube of points is rotated with a new vector
library and pushed in front of the camera. Dividing x and y by z makes far
points land closer to the centre, which gives the perspective.

### 3. Wireframe cube (2026-12-16)

![Wireframe cube](docs/wireframe.gif)

The cube is now a mesh: 8 shared corners and a list of the 12 edges between
them. Each frame, every corner is rotated, pushed in front of the camera and
projected, and the edges are drawn with a new DDA line function.

### 4. Matrices and backface culling (2026-12-16)

![Backface culling](docs/culling.gif)

Rotation, translation and perspective are now 4×4 matrices, combined into one
matrix per frame. The cube is drawn as triangles, and triangles facing
away from the camera are skipped, so the back of the cube no longer shows.

### 5. Filled triangles (2026-12-20)

![Filled cube](docs/filled.gif)

Triangles are now filled. Each pixel in a triangle's bounding box is tested
against its three edges with edge functions, and pixels inside are coloured.
Each face has its own colour, so the cube looks solid.

### 6. Flat shading (2026-12-20)

![Flat shaded cube](docs/shading.gif)

Each triangle's brightness now depends on how directly it faces a light from
the top left: the dot product of its normal and the direction back towards the
light. A little ambient light keeps faces turned away from going fully black.
