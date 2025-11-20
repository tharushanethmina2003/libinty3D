# Tiny3D: Wireframe Renderer in C

This project implements a simple 3D wireframe rendering engine in C from scratch. It includes matrix math, perspective projection, basic lighting, and animation using grayscale canvas output.

## Features

- Draw 2D lines with thickness
- 3D transformations (translate, rotate, scale)
- Perspective projection
- Wireframe rendering of arbitrary meshes
- Lighting using dot product and direction
- Soccer ball mesh rendering
- Animated rotating and orbiting 3D objects

## Build Instructions

### Prerequisites

- GCC or Clang (C99-compliant compiler)
- make (for building)
- Image viewer (e.g. eog, feh)
- ImageMagick (convert command, optional for GIFs)

### Build the Project

In the root folder of this project, run:
make

This will:

- Compile all source files into ./build/
- Create the static library libtiny3d.a
- Compile the demo executable as ./build/demo

To clean the build artifacts:
make clean

## Run the Demo

Run the built demo:
./build/demo

This will generate PGM image frames of the current demo in ./build/.

To create an animated GIF (requires ImageMagick):
make soccer_gif
make soccer_lighting_gif
make solar_gif
make cube_gif

## Project Structure

.
├── include/ # Header files
│ ├── canvas.h
│ ├── math3d.h
│ ├── renderer.h
│ ├── lighting.h
│ ├── quaternion.h
│ └── mesh.h
├── src/ # Source code
│ ├── canvas.c
│ ├── math3d.c
│ ├── renderer.c
│ ├── lighting.c
│ ├── quaternion.c
│ ├── mesh.c
│ └── animation.c
├── demo/
│ └── main.c # Demo launcher
├── build/ # Compiled objects and output frames
├── Makefile
└── README.md

## Demos

This project includes several demos representing incremental project tasks:

- Task 1: Clock face using 2D lines
- Task 2: Cube with manual transforms
- Task 3: Rotating soccer ball wireframe
- Task 4: Perspective projection with clipping
- Task 5: Multiple lit wireframe shapes in orbit

You can modify which animation runs by editing demo/main.c or calling different functions from animation.c.

## Using Tiny3D as a Library

You can integrate Tiny3D as a static library in your own C projects.

### 1. Build the Library

From the Tiny3D project folder:
make

This creates:

- build/libtiny3d.a → compiled static library
- include/ → header files for usage

### 2. Include Headers

In your own code:

```c
#include "canvas.h"
#include "math3d.h"
#include "renderer.h"
```

Use -I to include Tiny3D headers during compilation:
-I/path/to/tiny3d/include

### 3. Link the Library

Compile your code with:
gcc -I../tiny3d/include \
 my_program.c \
 ../tiny3d/build/libtiny3d.a \
 -lm -o my_program

Make sure to:

- Link libtiny3d.a after compiling it
- Link math (-lm)
- Provide full paths if needed

### 4. Example Usage

```c
#include "canvas.h"
#include "math3d.h"
#include "renderer.h"

int main() {
    canvas_t* canvas = create_canvas(400, 400);
    vec3_t vertices[] = { {-1,0,-5}, {1,0,-5} };
    int edges[][2] = { {0, 1} };

    mat4_t model = mat4_identity();
    mat4_t view = mat4_translate(0, 0, -5);
    mat4_t proj = mat4_perspective(60, 1.0f, 0.1f, 100.0f);

    render_wireframe(canvas, vertices, 2, edges, 1, model, view, proj);
    save_canvas_as_pgm(canvas, "output.pgm");
    free_canvas(canvas);
    return 0;
}
```

## 👨‍💻 Authors

CO1020 – Group 11
Course: Computer System Programming

Contributors:

- E/22/061
- E/22/253

## License

This project is for academic use in the CO1020 course. You may reuse or modify it for learning purposes with attribution.
