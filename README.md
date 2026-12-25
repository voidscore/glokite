# Glokite

Glokite is a lightweight desktop satellite map viewer written in C++17 and built on OpenGL 3.3 Core. The project aims to provide efficient, interactive map rendering with a focus on locally cached satellite imagery.

Glokite favors simplicity, explicit resource management, minimal dependencies, and a clear separation of responsibilities.

## Project Status

**Glokite is under active development.**

The current implementation provides the graphical foundation for the map viewer, including image tile rendering, camera movement, and interactive zooming. A complete multi-tile map system is planned.

## Dependencies

| Dependency | Purpose |
| --- | --- |
| [GLFW](https://www.glfw.org/) | Window management, OpenGL contexts, and input |
| [GLAD](https://github.com/Dav1dde/glad) | OpenGL function loading |
| [GLM](https://github.com/g-truc/glm) | Vector and matrix mathematics |
| [stb_image](https://github.com/nothings/stb) | Image decoding |

Third-party dependencies are located in `external/` and integrated into the CMake build.

## Building

### Requirements

- C and C++ compilers with C++17 support.
- CMake 3.19 or newer, subject to dependency requirements.
- Python 3.
- An OpenGL 3.3 Core-compatible graphics driver.
- Linux with X11 development libraries.

The current build configuration targets Linux with X11. Ensure the external dependency directories are populated before building.

### Build and Run

From the project root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/glokite
```

The current test renderer may require a local image at its configured path.

## Architecture

Glokite is organized into several independent areas of responsibility:

- **Application** — application lifecycle and event coordination.
- **Platform** — window management, graphics contexts, and user input.
- **Rendering** — frame rendering and graphics resource management.
- **Camera** — view transformations and interactive navigation.
- **Image processing** — image loading and decoding.

### Project Layout

```text
glokite/
├── external/       # Third-party dependencies
├── scripts/        # Build-time generation tools
├── shaders/        # GLSL shader sources
├── src/            # Application source code
├── CMakeLists.txt
├── version.json
└── README.md
```

GLSL shaders and project version information are embedded at build time. The root `version.json` serves as the single source of truth for the project version.
