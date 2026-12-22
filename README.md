# ft_vox

ft_vox is a voxel terrain engine written in C++23 and rendered with Vulkan. It procedurally generates a large, continuously expanding world from seeds, with chunk streaming, biome transitions, caves, entities, texture atlases, greedy meshing, and a real-time debug interface.

## Features

- Procedural infinite terrain generation using deterministic seeds
- Chunk-based world generation and caching
- Multiple biomes, including oceans, plains, forests, deserts, tundra, mountains, snowy regions, jungles, and badlands
- Terrain transitions and biome-dependent blocks
- Cave generation
- Trees, cactus, bushes, pumpkins, and lily pads
- Greedy meshing to reduce mesh complexity
- Vulkan rendering with frustum culling, fog, and skybox support
- Block breaking by raycasting
- Asynchronous chunk generation
- ImGui debug interface with FPS, frametime, GPU information, coordinates, biome, seed, speed, and render-distance controls
- Adjustable field of view and movement speed

## Controls

| Input | Action |
| --- | --- |
| `W` / `A` / `S` / `D` | Move |
| `Left Ctrl` | Move down |
| `Space` | Move up |
| `Left Shift` | Turbo movement |
| Mouse | Look around |
| Mouse wheel | Zoom |
| Left click | Break a block |
| `Left Alt` | Toggle mouse capture |
| `F3` | Toggle the debug interface |
| `R` | Reset the camera |
| `Escape` | Quit |

The default render distance is 15 chunks. It can be changed from the ImGui interface by pressing `F3`.

## Requirements

ft_vox is currently prepared for Linux with X11.

- A C++23-capable compiler, such as recent GCC
- GNU Make
- Vulkan
- GLFW
- GLM
- Vulkan validation libraries and development headers for Vulkan 1.4
- CMake
- `curl`
- `git`

The project includes the Vulkan SDK, GLM, ImGui, and shader binaries in `librairies/` and `shaders/` when dependencies are already prepared.

## Build and Run

### Using the Makefile

From the project root:

```bash
make install
make
make run
```

`make install` runs `setup.sh` to download missing dependencies and compile the shaders.

To build and run in debug mode:

```bash
make debug
make run_debug
```

The executable name is `ft_vox`.

### Using a Specific Seed

Pass a string seed as the sole argument:

```bash
./ft_vox my-world
```

If no seed is provided, the application generates a random one.

The active seed is displayed in the `F3` interface and can be copied from there.

### Make Targets

| Target | Description |
| --- | --- |
| `make` | Build the release executable |
| `make install` | Install/download dependencies and compile shaders |
| `make debug` | Build with debug symbols and AddressSanitizer |
| `make run` | Build and run the release executable |
| `make run_debug` | Build and run the debug executable |
| `make clean` | Remove object and dependency files |
| `make fclean` | Remove build products and the executables |
| `make ffclean` | Also remove downloaded libraries and compiled shaders |
| `make re` | Fully rebuild from a clean state |
| `make valgrind` | Run the executable with Valgrind |
| `make size` | Report source file count and source line count |

## Project Structure

```text
assets/             Block textures and resource data
includes/           Public C++ headers
librairies/         Vendored and downloaded dependencies
shaders/            GLSL sources and compiled SPIR-V shaders
sources/
  Vulkan/           Vulkan initialization and rendering helpers
  Camera.cpp        Camera movement and view vectors
  Chunk.cpp         Chunk voxel and mesh generation
  World.cpp         Chunk streaming, caching, and updates
  biomes.cpp        Biome and terrain selection
  break_block.cpp   Raycasting and block removal
  greedy_meshing.cpp Visible-face greedy meshing
  events.cpp        Keyboard, mouse, and scroll handling
```

## Technical Overview

The world is divided into 32 x 32 chunks, with a height of 256 voxels. A camera-relative chunk manager generates nearby chunks on a worker thread pool, caches out-of-range chunks, and uploads ready chunks to Vulkan.

Chunk vertices are generated with greedy meshing: adjacent exposed faces sharing the same voxel type are combined into larger quads. Frustum culling then limits rendering to chunks intersecting the camera frustum.

Biome selection uses seeded two-dimensional noise for continentalness, temperature, and humidity. The selected biome determines terrain height, surface material, entities, and nearby biome transitions. Caves are generated from three-dimensional simplex noise.

## Troubleshooting

If the application cannot find Vulkan:

```bash
source librairies/VulkanSDK/setup-env.sh
./ft_vox
```

If shaders need recompilation:

```bash
./shaders/compile.sh
```

The application requires a Vulkan-capable GPU and a compatible Vulkan driver.