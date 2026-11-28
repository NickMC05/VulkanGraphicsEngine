# Vulkan Renderer

A C++ Vulkan rendering project with a window, swapchain, graphics pipeline, model and texture loading, camera controls, point lights, and an ImGui debug overlay.

## Features

- Vulkan device, window, and swapchain management
- Render pipeline and descriptor management
- Model and texture loading
- Point-light rendering
- Keyboard-controlled camera
- ImGui debug display

## Technology and dependencies

- C++17
- Vulkan SDK, including `glslc`
- GLFW, GLM, Dear ImGui, and tinyobjloader
- MinGW-w64 `g++` and GNU Make

The current Makefile is configured for Windows and links against the Windows Vulkan SDK and GLFW libraries.

## Configuration

The Makefile reads `VULKAN_SDK_PATH` and `TINYOBJ_PATH` from a local `.env` file. Set these paths to match your installation. Keep machine-specific `.env` files out of version control; provide a `.env.example` with generic values instead.

Example:

```text
VULKAN_SDK_PATH=C:/VulkanSDK/<installed-version>
TINYOBJ_PATH=include/tinyobjloader
```

## Build and run

From the repository root, after installing the dependencies and setting the local paths:

```bash
make
```

The build produces `a.out.exe`. Run it from the repository root so the relative model and shader paths resolve.

## Camera controls

| Key | Action |
|---|---|
| `W`, `A`, `S`, `D` | Move forward, left, backward, and right |
| `E`, `Q` | Move up and down |
| Arrow keys | Look around |

## Project structure

```text
include/       Third-party headers and libraries
models/        Model assets
shaders/       Vertex and fragment shaders
src/engine/    Vulkan device, renderer, swapchain, buffers, and model code
src/engine/systems/
               Rendering systems
```

## Scope

This repository is a Vulkan rendering project/prototype. Document additional platforms only after the build has been verified on them.
