# CPU Software Renderer

A software renderer written in C. All pixels are drawn on the CPU into a
framebuffer, and SDL3 is used to display it in a window.

![Doom fire effect](docs/fire.gif)

## Compile and run

```sh
git clone --recurse-submodules https://github.com/moononline-eng/CPU-Software-Renderer.git
cd CPU-Software-Renderer
make
make run
```

## Doom fire effect

A recreation of the fire effect from PSX DOOM. Each pixel stores a heat value.
Every frame, heat rises one row, drifts sideways at random and slowly cools.
A 37-colour palette turns the heat values into colours, from black through red
and orange to white.
