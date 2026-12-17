# Computer Graphics

Two C++ programs that use OpenGL, GLUT and the GLUI interface library.

| Program | What it does |
|---|---|
| [`cube_transformations.cpp`](cube-transformations/cube_transformations.cpp) | Applies translation, scaling and rotation to a wireframe cube with hand-written 4×4 matrices. A menu selects the combination. |
| [`perspective_cube.cpp`](perspective-cube/perspective_cube.cpp) | Shows a coloured cube in perspective, with controls for the camera, position, scale and rotation. |

## Building

Requires GLUT (or freeglut) and GLUI. On Linux:

```bash
g++ perspective-cube/perspective_cube.cpp -o perspective_cube -lglui -lglut -lGLU -lGL
```
