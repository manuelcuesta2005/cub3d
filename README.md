<div align="center">

# cub3D

**A first-person 3D maze in C, drawn with raycasting, in the style of Wolfenstein 3D.**

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![MiniLibX](https://img.shields.io/badge/MiniLibX-X11-555?style=flat-square)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=flat-square&logo=linux&logoColor=black)
![Valgrind](https://img.shields.io/badge/valgrind-0_errors-3fb950?style=flat-square)
![42 Madrid](https://img.shields.io/badge/42-Madrid-000?style=flat-square&logo=42&logoColor=white)

<img src="assets/gameplay.svg" width="880" alt="Frames captured from the running game while walking through the example map, with the key pressed at each moment">

</div>

## About

cub3D reads a `.cub` file with a map, four wall textures and two colours, checks it, and opens a window where you walk through the maze in first person. There is no 3D engine behind it. Every frame is built by casting one ray per screen column across a 2D grid.

## How raycasting works

<div align="center">
<img src="assets/raycast.svg" width="880" alt="The player turns on a top-down map, one ray per screen column hits a wall, and the 3D view on the right is built from the distances">
</div>

1. **One ray per column.** The ray's direction is the player's direction plus a slice of the camera plane. The plane has a length of `0.66`, which gives a field of view of about 66°.
2. **DDA.** The ray moves from one grid line to the next and checks only the cells it actually crosses, until it reaches a `1`.
3. **Perpendicular distance.** The distance is measured to the camera plane, not to the player, so straight walls do not bend into a fish-eye.
4. **Wall height.** Column height = `screen height / distance`. The column is drawn with the texture for the side that was hit (north, south, east or west), with the ceiling colour above it and the floor colour below.

The animation above runs the same DDA on the real `example.cub` map.

## Map validation

The game only starts with a valid map. Every error prints `Error` and a reason, frees what was allocated and exits with code 1.

<div align="center">
<img src="assets/errors.svg" width="880" alt="Terminal output of the build and of each invalid map with its error message">
</div>

The checks cover:

- the `.cub` extension
- the six header lines (`NO`, `SO`, `WE`, `EA`, `F`, `C`)
- RGB values from 0 to 255
- exactly one player
- only `0 1 N S E W` and spaces in the map
- a map closed on every side, with no floor cell touching a space

## Build and run

Linux with X11 is required, because MiniLibX uses the X11 backend.

```bash
sudo apt install gcc make libx11-dev libxext-dev libbsd-dev   # Debian / Ubuntu
git clone https://github.com/manuelcuesta2005/cub3d.git && cd cub3d
make                     # also clones libft and minilibx-linux into .deps/
./cub3D example.cub      # the name of a file inside maps/
```

| Key | Action |
|---|---|
| `W` `S` | move forward / back |
| `A` `D` | move left / right |
| `←` `→` | rotate the camera |
| `ESC` or the window's close button | quit |

`make clean` removes the objects. `make fclean` also removes `.deps/` and the binary.

## The `.cub` format

```
NO ./textures/wall1.xpm      north wall texture
SO ./textures/wall2.xpm      south
WE ./textures/wall3.xpm      west
EA ./textures/wall4.xpm      east
F 0,143,57                   floor colour (R,G,B)
C 0,0,255                    ceiling colour

        1111111111111
        1000000000001
111111111011000001N01        N, S, E or W: player start and facing
100000000011000001111
11111111111111111            1 wall · 0 floor · space = outside the map
```

## Project structure

```
src/
├── main.c, setup.c          entry point and start-up order
├── map_reader.c             reads the file
├── header_parser.c          texture and colour lines
├── map_textures.c           loads the XPM textures
├── map_complete.c           pads rows to a rectangle
├── map_validate.c           closed map, valid characters, one player
├── map_utils.c
├── mlx_setup.c, mlx_hooks.c window, image buffer and input hooks
├── cleanup.c, exit.c        frees memory on every exit path
└── draw_and_render/
    ├── raycasting.c         DDA and wall distances
    ├── rendering.c, draw.c  textured columns, floor and ceiling
    ├── draw_utils.c, utils.c
    └── player.c             movement with wall collisions, rotation
maps/       example, basic and spaced maps, plus error1-5 for invalid input
textures/   XPM wall textures
```

**Dependencies** are cloned by the Makefile:
- [MyLibrary](https://github.com/Davter17/MyLibrary): libft, ft_printf and get_next_line
- [minilibx-linux](https://github.com/42Paris/minilibx-linux)

## Authors

<a href="https://github.com/manuelcuesta2005"><img src="assets/author-manuelcuesta2005.svg" width="420" alt="Manuel Cuesta"></a>
<a href="https://github.com/Davter17"><img src="assets/author-Davter17.svg" width="420" alt="Mario Picó"></a>
