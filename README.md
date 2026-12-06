# 3D Sphere Collision Simulation

Sphere collision simulation ("billiard balls") assignment. Spheres with random positions and velocities move inside a cubic box and collide with each other and with the walls, using perfectly elastic collisions. Written in C with the [raylib](https://www.raylib.com/) library.

Video explaining the code: [PUT THE YOUTUBE LINK HERE]

## Building and running

Requires raylib 5.x. The easiest way is a CMake project that downloads raylib (as CLion does), or, with raylib installed for MinGW:

```
gcc main.c -o simulador -lraylib -lopengl32 -lgdi32 -lwinmm -lm
```

The program reads `config.txt` from the folder **it is run from**. If the file does not exist, it asks for the values in the terminal before opening the window (pressing Enter keeps the default value).

## config.txt

```
num_esferas = 80
largura = 1280
altura = 720
vel_media = 8.0
dt = 0.016
caixa = 8.0
raio = 0.8
```

Keep the spaces around the `=` and use a dot as the decimal separator. The keys are in Portuguese, matching the code.

| Parameter | Meaning | Unit |
| :--- | :--- | :--- |
| `num_esferas` | number of spheres (2 to 2000) | |
| `largura`, `altura` | window width and height | pixels |
| `vel_media` | average magnitude of the initial velocity | m/s |
| `dt` | integration time step | s |
| `caixa` | half of the cube's side length | m |
| `raio` | sphere radius | m |

The units are only a reference (SI, with a mass of 1 kg per sphere). Since the collisions are elastic, the physics is the same at any scale.

## Controls

| Key / mouse | Action |
| :--- | :--- |
| `Space` | pause |
| `S` | slow motion (1/4 of `dt`) |
| `R` | restart the simulation |
| `C` | toggle automatic camera rotation |
| Left button + drag | rotate the camera |
| Mouse wheel | zoom |

The screen shows FPS, number of spheres, total kinetic energy and collisions in the current frame. The energy should stay practically constant. Spheres that collide flash yellow for a moment.

## How it works

- Positions and velocities are stored in arrays of size N (`x, y, z, vx, vy, vz`).
- Every frame: `x = x + vx * dt` (and the same for `y` and `z`), then the walls and all sphere pairs are checked.
- Sphere-sphere collision: the normal `n` points from one center to the other, and `vn` is the relative velocity along `n`. If `vn < 0` the spheres are approaching, and since the masses are equal and the collision is elastic, they swap their velocity components along `n`. The perpendicular component does not change.
- Since `dt` is fixed, spheres penetrate each other slightly before the collision is detected. To correct this, the exact contact time is computed (a quadratic equation), the collision is applied at that instant, and the rest of the step is redone with the new velocities.
- The shader (diffuse lighting and specular highlight) is only visual and does not affect the physics.

Limitation: collision detection checks every pair, so the cost grows with the square of N.
