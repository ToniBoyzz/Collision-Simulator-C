# 3D Sphere Collision Simulation

A real-time 3D elastic collision simulation built in C using [raylib](https://www.raylib.com/) and custom GLSL shaders[cite: 1].

## Features

- 3D elastic sphere-to-sphere and wall collisions inside a cubic bounding box[cite: 1].
- Custom Blinn-Phong lighting shader with collision color flash feedback[cite: 1].
- Real-time metrics overlay (FPS, sphere count, total kinetic energy, collisions per frame)[cite: 1].
- External `config.txt` file support with interactive terminal fallback[cite: 1].

## Controls

| Key / Input | Action |
| :--- | :--- |
| `Space` | Pause / Resume simulation[cite: 1] |
| `S` | Toggle slow motion (`0.25x` speed)[cite: 1] |
| `R` | Reset simulation[cite: 1] |
| `C` | Toggle automatic camera rotation[cite: 1] |
| `Left Click + Drag` | Orbit camera[cite: 1] |
| `Mouse Scroll` | Zoom in / out[cite: 1] |

## Configuration (`config.txt`)

You can customize the simulation by editing `config.txt` in the root directory[cite: 1]:

```ini
num_esferas = 80
largura = 1280
altura = 720
vel_media = 8.0
dt = 0.016
caixa = 8.0
raio = 0.8
