# Ants Simulation

A small ant colony that is fun to watch. Ants wander around, find food and carry it home.
They follow simple rules: go where it smells the most, with a slight deviation.

- Ants leave one pheromone on the way from the home and another one on the way from food.
- The orange trail on the screen shows the pheromone that leads to food. The one that leads home is not shown.
- Pheromone evaporates, so unused trails disappear.

## Controls

| Input | Action |
|---|---|
| Space | Pause or continue |
| `+` / `-` | Double or halve the speed |
| Left mouse button | Draw food |
| Right mouse button | Draw walls |
| Shift + any of these buttons | Erase food and walls |

The window title shows the chosen speed, the real speed and the seed.
The real speed is lower than the chosen one if the computer is too slow.

## Repeating a run

Pass the seed from the window title as an argument:

```
Ants_Simulation.exe 12345
```

The same settings and seed give the same run. Anything drawn with the mouse is not repeated.

## Settings

Everything that can be tuned is in `Settings.h`. Rebuild the program after changing it.

## Building

Windows, CMake 3.21 or newer and Visual Studio with C++ are required. SDL2 is included in `lib/SDL`.

```
cmake -B build
cmake --build build --config Release
```
