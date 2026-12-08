# Cozy Rainy Night Room — OpenGL

An interactive 3D bedroom diorama on a rainy night, built in **C++** with **OpenGL 3.3 Core Profile**, **GLFW 3**, **GLAD**, **GLM**, and **GLSL 3.30** in **Microsoft Visual Studio**.

Every object in the scene—furniture, architecture, exterior buildings, and falling raindrops—is constructed from a **single reusable 24-vertex unit cube** (`36` indices) transformed per frame via `translate × scale × centring` matrices, without any external 3D models or texture files.

---

## Output Screenshots

> Place 2–3 screenshots in `screenshots/` (`output1.png`, `output2.png`, `output3.png`):

| Wide Interior View | Cozy Lamp & Ceiling Spotlight | Rainy Night Window & Exterior |
| :---: | :---: | :---: |
| ![Wide Interior View](screenshots/output1.png) | ![Cozy Lamp & Ceiling Spotlight](screenshots/output2.png) | ![Rainy Night Window](screenshots/output3.png) |

---

## Key Highlights

- **Single-Primitive Scene**: **439 cubes per frame** (**5,268 triangles**) rendered from one VAO across **20 named scene functions** sharing a single `drawCube` helper.
- **~40 Distinct RGB Materials**: Wood, fabric, metal, foliage, books, and emissive/glowing surfaces.
- **Per-Pixel Phong Shading**: Evaluates ambient, diffuse, and specular lighting per pixel (chosen over Gouraud shading to eliminate visible seams across walls of varying sizes).
- **Two Shader Programs**:
  - **Lighting** (`vertexShaderForPhongShading.vs` + `fragmentShaderForPhongShading.fs`) for walls, floor, ceiling, and furniture.
  - **Flat / Emissive** (`vertexShader.vs` + `fragmentShader.fs`) for glowing surfaces (lamp bulbs, window panes, street lamp head) so they remain bright independent of distance attenuation.
- **6 Active Lights**: **4 Point Lights** and **2 Spotlights** with distance attenuation.
- **3 Independent Delta-Time Animations**: Momentum-based ceiling fan, hinged door, and continuous wrapping rain.

---

## Tools & Technologies

| Component | Version / Role |
| :--- | :--- |
| **Language** | C++ |
| **Graphics API** | OpenGL 3.3 Core Profile |
| **Windowing & Input** | GLFW 3 (`1920×1080` fullscreen / windowed) |
| **Function Loader** | GLAD |
| **Mathematics** | GLM (`vec3`, `mat4`, `translate`, `rotate`, `scale`, `lookAt`, `perspective`) |
| **Shading Language** | GLSL 3.30 |
| **IDE** | Microsoft Visual Studio |

---

## Scene Design & Coordinate System

The room spans **x ∈ [−5, +5]**, **z ∈ [−5, +5]**, with the floor at **y = 0** and walls **4.5 units** high. Every cube applies the centring transform:

```cpp
model = alTogether * translate2 * scale * translate(-0.5, 0, -0.5);
```

### Room Layout
| Wall | Plane | Contents |
| :--- | :--- | :--- |
| **Bed wall** | `x = -5` | Bed, nightstand (side table), wall strip light |
| **Window wall** | `x = +5` | Window opening, computer desk, chair |
| **Shelf wall** | `z = -5` | Bookshelf (27 procedurally varied books), open shelf unit, sofa |
| **Door wall** | `z = +5` | Hinged door opening, wardrobe, dressing table, wall switch board |

### Scene Decomposition (439 Cubes / Frame)
| Object | Cubes | Object | Cubes |
| :--- | :---: | :--- | :---: |
| `outsideScene` (grass, 60-board fence, street lamp, 6 buildings) | 155 | `sofa` | 14 |
| `rain` | 70 | `computerTable` | 14 |
| `bookshelf` | 39 | `ceilingFan` | 12 |
| `dressingTable` | 26 | `room` | 11 |
| `openShelf` | 25 | `wardrobe` | 10 |
| `chair` | 9 | `sideTable` | 9 |
| `bed` | 7 | `windowFrame` | 7 |
| `tableLamp` | 7 | `ceilingLamp` | 6 |
| `switchBoard` | 8 | `floorMattress` | 4 |
| `wallStripLight` | 4 | `door` | 2 |

---

## Lighting & Animations

### Lighting Configuration
| # | Type | Position | Fixture | Key |
| :---: | :--- | :--- | :--- | :---: |
| 1 | Point | `(-4.70, 3.86, 0.00)` | Wall strip light | `2` |
| 2 | Point | `(-4.55, 1.05, -1.70)` | Table lamp bulb | `3` |
| 3 | Point | `(0.00, 3.60, 0.00)` | Hidden room fill light | `2` |
| 4 | Point | `(6.50, 2.60, 0.00)` | Hidden outside fill light | `2` |
| 5 | Spot | `(-3.45, 2.95, 0.00)` | Ceiling lamp bulb | `4` |
| 6 | Spot | `(12.00, 3.35, 4.50)` | Street lamp head | `5` |

### Animations
| Animation | Key | Behaviour |
| :--- | :---: | :--- |
| **Ceiling Fan** | `8` | Accelerates at `70 °/s²` up to `220 °/s` (~3.1 s) and coasts down at `35 °/s²` (~6.3 s) |
| **Door** | `9` | Rotates smoothly about its hinge edge between `0°` and `90°` at `90 °/s` |
| **Rain** | `0` | 70 drops fall continuously outside the window using `fmod()` wrapping |

---

## Controls

| Key | Function | Key | Function |
| :--- | :--- | :--- | :--- |
| `W` `A` `S` `D` | Move camera | `4` | Toggle ceiling spotlight |
| **Mouse** | Look around | `5` | Toggle street lamp spotlight |
| **Scroll** | Zoom in / out | `8` | Toggle ceiling fan |
| `1` | Master switch (all lights ON/OFF) | `9` | Open / close door |
| `2` | Toggle wall strip + fill lights | `0` | Toggle rain |
| `3` | Toggle table lamp | `Esc` | Exit |

---

## Project Structure

```text
├── main.cpp                                # Scene geometry, lighting, animation, input, render loop
├── shader.h                                # Shader compiler/linker and uniform helpers
├── camera.h                                # First-person camera (builds view matrix via glm::lookAt)
├── basic_camera.h                          # Base camera helper
├── pointLight.h                            # Point light uniform manager (4 slots)
├── spotlight.h                             # Spotlight uniform manager (inner/outer cone cosines)
├── sphere.h                                # Sphere primitive helper
├── vertexShaderForPhongShading.vs          # Phong vertex shader
├── fragmentShaderForPhongShading.fs        # Per-pixel Phong fragment shader
├── vertexShader.vs / fragmentShader.fs     # Flat emissive shader pair
├── vertexShaderForGouraudShading.vs / .fs  # Gouraud shader pair
├── Lighting.sln / Lighting.vcxproj         # Visual Studio solution & project
└── CMakeLists.txt                          # CMake build configuration
```

---

## How to Run (Visual Studio)

1. Ensure **GLAD**, **GLFW 3**, and **GLM** are configured in Visual Studio (the project references `C:\opengl\glad.c`, `glfw3.lib`, and `opengl32.lib`).
2. Open `Lighting.sln` in **Microsoft Visual Studio**.
3. Select **Debug | x64** (or **Release | x64**).
4. Press **F5** or **Ctrl + F5** to build and run.

---

## Limitations & Future Work

- **No Shadow Mapping**: Standard Phong shading does not cast shadows across occluding furniture; adding depth-pass shadow mapping is the primary next step.
- **No Textures**: Surfaces use flat RGB materials; texturing would require per-face UV coordinates.
- **No Collision Detection**: Free-fly camera can pass through walls and furniture.
