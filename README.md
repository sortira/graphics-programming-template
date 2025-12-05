OpenGL Template (Win32)

This template provides a minimal Win32 + OpenGL example that draws a colored triangle using the fixed-function pipeline.

Files:
- `src/main.c` — minimal Win32 program that creates an OpenGL context and renders a triangle.
- `build.bat` — builds with `gcc` (MinGW-w64 / MSYS2). Edit if using a different toolchain.
- `run.bat` — runs the produced binary (`bin\main.exe`).
- `bin/` — output folder for the executable.

Prerequisites (one of these):
- MinGW-w64 (recommended): install and make sure `gcc` is on your PATH.
  - If using MSYS2, install `mingw-w64-x86_64-gcc` and use the MinGW64 shell.
- Visual Studio: you can build `src\main.c` with `cl` and link with `opengl32.lib` and `gdi32.lib`.

Build instructions (MinGW example):
- Open a Powershell or cmd with `gcc` on PATH.
- Run:

  build.bat

- Then run:

  run.bat

Notes:
- This example uses legacy OpenGL (glBegin/glEnd). It's intentionally minimal so you can start experimenting without installing extra libraries (GLFW/GLAD/GLM).
- For modern OpenGL, consider adding `GLFW` (for context/input) and a loader like `glad` or `glew`.

If you want I can:
- Add a `CMake` or `Makefile` setup.
- Replace the example with a GLFW+GLAD modern OpenGL starter.
- Add tutorial examples (triangle, transformations, lighting).

Enjoy your graphics course experiments!