# Ants Simulation

A small ant colony that is fun to watch. Ants wander around, find food and carry it home.
They follow simple rules: go where it smells the most, with a slight deviation.

- Ants leave one pheromone on the way from the home and another one on the way from food.
- The orange trail on the screen shows the pheromone that leads to food.
- The purple trail shows the pheromone that leads home. It is hidden at first, press H to see it.
- Pheromone evaporates, so unused trails disappear.

## Start menu

The menu opens before the simulation. It changes the type and the size of the map, the number of ants, food and walls,
how the ants move and the seed. The menu remembers the choice until the program is closed,
then it starts with the values from `Settings.h` again.

| Input | Action |
|---|---|
| Up / Down | Choose a row |
| Left / Right or a click on `<` `>` | Change the value |
| Digits, Backspace | Type the seed |
| Ctrl + V | Paste the seed |
| Enter or a click on Start | Start the simulation |

### Map types

The menu shows only the settings of the chosen map.

- **Walls**: food and straight walls in random places. `Wall count` is the number of walls.
- **Maze**: the home is in the middle, food is in random rooms. `Maze corridor` is the width of the corridors,
  `Maze loops` is the share of walls removed to make more than one way. Food is never wider than a corridor.

## Controls in the simulation

**Time**

| Input | Action |
|---|---|
| Space | Pause or continue |
| `+` / `-` | Double or halve the speed |
| R | Restart with the same settings and seed |
| M | Go back to the start menu to change the settings |

**World**

| Input | Action |
|---|---|
| Left mouse button | Draw food |
| Right mouse button | Draw walls |
| Shift + any of these buttons | Erase food and walls |
| A | Add ants, 10 by default |
| Ctrl + C | Copy the seed |

**View**

| Input | Action |
|---|---|
| F | Show or hide the pheromone that leads to food |
| H | Show or hide the pheromone that leads home |
| V | Turn drawing off or on |

Without drawing the simulation goes on and can run faster at high speeds. The mouse does not draw food and walls then.

The window title shows the chosen speed, the real speed and the seed.
The real speed is lower than the chosen one if the computer is too slow.

## Repeating a run

Copy the seed with Ctrl + C and paste it into the start menu with Ctrl + V, or pass it as an argument to fill it in there:

```
Ants_Simulation.exe 12345
```

The same settings, including the ones chosen in the menu, and the same seed give the same run.
Anything drawn with the mouse and ants added with A are not repeated.

## Settings

Everything that can be tuned is in `Settings.h`. Rebuild the program after changing it.
The rows of the start menu and their limits are in `app/StartMenu.cpp`.

## Building

Windows, CMake 3.21 or newer and Visual Studio with C++ are required. SDL2 is included in `lib/SDL`.

```
cmake -B build
cmake --build build --config Release
```
