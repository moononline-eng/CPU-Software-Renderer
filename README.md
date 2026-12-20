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

The GIFs for entries 2–7 were made by Claude (Anthropic's AI assistant), with a
separate program that uses the renderer's own drawing code at each step and
saves the frames instead of opening a window.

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

### 7. Loading OBJ models (2026-12-21)

![Stanford bunny](docs/bunny.gif)

Models are now loaded from .obj files into dynamic arrays instead of being
hardcoded. Here the Stanford bunny (69,451 triangles) is rendered with
backface culling and flat shading.

### 8. 1080p and benchmark (2026-12-21)

| | |
|:-:|:-:|
| ![Teapot](docs/1080p-teapot.gif) | ![Cow](docs/1080p-cow.gif) |
| ![Beetle](docs/1080p-beetle.gif) | ![Stanford bunny](docs/1080p-stanford-bunny.gif) |
| ![Max Planck](docs/1080p-max-planck.gif) | |

The framebuffer is now 1920×1080, and an FPS counter in the window title shows
the frame rate and how long each frame takes to render. The GIFs are rendered
at 1080p and scaled down to 480×270.

Average and worst render time per frame over a full rotation, with each model
framed to fit the screen. Single thread on an AMD Ryzen 7 9800X3D. 60 FPS
needs under 16.7 ms.

| Model | Triangles | Average | Worst | Max FPS |
|---|--:|--:|--:|--:|
| Cube | 12 | 1.39 ms | 2.31 ms | ~720 |
| Beetle | 2,053 | 1.16 ms | 1.67 ms | ~860 |
| Cow | 5,804 | 1.76 ms | 2.44 ms | ~570 |
| Teapot | 6,320 | 1.40 ms | 2.08 ms | ~710 |
| Stanford bunny | 69,451 | 5.38 ms | 7.07 ms | ~185 |
| Max Planck | 99,991 | 8.73 ms | 10.15 ms | ~115 |

Render time is clearing the screen and drawing all triangles; copying the frame
to the window is not included.

The benchmarks and the 1080p GIFs were made by Claude (Anthropic's AI
assistant), with a separate program that uses the renderer's own drawing code
without opening a window.
