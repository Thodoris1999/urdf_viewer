# ocrb

A minimal GUI for visualizing URDFs with controls to play with joint values, built on the [bolt](https://github.com/Thodoris1999/bolt) rendering library (GLFW + OpenGL backend).

## System dependencies

- CMake >= 3.12
- A C++20 compiler
- Vulkan headers
- GLFW3
- Assimp

Everything else (imgui, urdf parser, tinyxml2, bolt itself and its own vendored deps like glad/csp) is vendored under `extern/` or pulled in as git submodules.

## Building

```sh
git clone --recurse-submodules <this-repo-url>
cd ocrb
cmake -S . -B build
cmake --build build --parallel $(nproc)
```

If you already cloned without `--recurse-submodules`, run:

```sh
git submodule update --init --recursive
```

## Running

```sh
./build/robotVis path/to/robot.urdf
```

e.g. `./build/robotVis assets/ur5/ur5.urdf`
