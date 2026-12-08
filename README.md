# Cozy Rainy Night Room — OpenGL

A 3D Graphics and Animation project built with **OpenGL**, **GLFW**, **GLAD**, and **GLM** in **Microsoft Visual Studio**, depicting a cozy furnished bedroom on a rainy night with interactive lighting, Phong/Gouraud shading, and smooth animations.

---

## Output Screenshots

> Add 2–3 screenshots captured from running the application in Visual Studio into a `screenshots/` folder (e.g., `screenshots/output1.png`, `screenshots/output2.png`, `screenshots/output3.png`):

| Room Overview | Cozy Lamp & Night Mood | Outside Rain & Window View |
| :---: | :---: | :---: |
| ![Room Overview](screenshots/output1.png) | ![Cozy Lamp Mood](screenshots/output2.png) | ![Rainy Night Window](screenshots/output3.png) |

---

## Features

### 3D Scene & Furniture
- **Room & Architecture**: Walls, floor, ceiling, animated hinged **door**, and **window frame** looking out to the night scene
- **Bedroom Furniture**: Bed, floor mattress, wardrobe, bookshelf, open shelf, sofa, dressing table, side table, computer table, and chair
- **Exterior**: Outside rainy night scene with falling animated rain and street lamp spotlight

### Lighting & Shaders
- **Phong Shading** (`vertexShaderForPhongShading.vs`, `fragmentShaderForPhongShading.fs`) & **Gouraud Shading** (`vertexShaderForGouraudShading.vs`, `fragmentShaderForGouraudShading.fs`)
- **Point Lights** (`pointLight.h`):
  - Wall strip light (`wallStripLight`) paired with room center & outside fill lights
  - Table lamp (`tableLamp`)
- **Spotlights** (`spotlight.h`):
  - Ceiling lamp spotlight (`ceilingLamp`)
  - Street lamp spotlight outside the window
- **Emissive / Glow Shader** (`vertexShader.vs`, `fragmentShader.fs`) for light sources and switches (`switchBoard`)

### Animations
- **Ceiling Fan**: Smoothly accelerates up to full speed (`220 deg/s`) when turned on and coasts down gradually when turned off
- **Door**: Smoothly swings open (`90 deg`) and shut (`0 deg`)
- **Rain**: Continuous falling rain animation outside the window

---

## Controls

### Camera Movement
- `W` / `A` / `S` / `D` — Move camera forward / left / backward / right
- **Mouse** — Look around
- **Scroll Wheel** — Zoom in / out
- `Esc` — Close application

### Lights & Animations
- `1` — Master switch (all lights ON / OFF)
- `2` — Wall strip light + room/window fill lights ON / OFF
- `3` — Table lamp ON / OFF
- `4` — Ceiling spotlight ON / OFF
- `5` — Street lamp spotlight ON / OFF
- `8` — Ceiling fan ON / OFF
- `9` — Door Open / Close
- `0` — Rain ON / OFF

---

## Project Structure

```text
├── main.cpp                                # Main application, scene geometry, lighting, & animation loop
├── shader.h                                # Shader loader and uniform helpers
├── camera.h / basic_camera.h               # Camera classes
├── pointLight.h / spotlight.h              # Light abstractions
├── sphere.h                                # Sphere geometry helper
├── vertexShader*.vs / fragmentShader*.fs   # GLSL vertex & fragment shaders
├── Lighting.sln / Lighting.vcxproj         # Visual Studio 2022 solution & project
└── CMakeLists.txt                          # CMake build configuration
```

---

## How to Run (Visual Studio)

1. Ensure **OpenGL dependencies** (**GLAD**, **GLFW3**, **GLM**) are installed and configured in Visual Studio (the project expects `C:\opengl\glad.c` and `glfw3.lib` / `opengl32.lib` on the include & library paths).
2. Open `Lighting.sln` in **Microsoft Visual Studio**.
3. Select **Debug | x64** (or **Release | x64**).
4. Press **F5** (or **Ctrl + F5**) to build and run.
