#ifndef ANTS_SIMULATION_SETTINGS_H
#define ANTS_SIMULATION_SETTINGS_H

struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

// To add a map, add its type here, its name and settings to app/StartMenu.cpp and its generator to the constructor of Map
enum MapType {
    MAP_RANDOM_WALLS,
    MAP_MAZE,
    MAP_TYPE_COUNT
};

// Everything that can be tuned in the program. Angles are in degrees, distances are in cells, a cell is one pixel.
struct Settings {
    unsigned int seed = 0; // the same seed repeats the run, 0 chooses a new one every time

    // World
    int width = 900;
    int height = 600;
    int mapType = MAP_RANDOM_WALLS; // one of MapType, int to be changed in the menu like other numbers
    int antCount = 100;
    int spawnedAntCount = 10; // added to the colony with one key press
    int homeRadius = 1;
    int foodRadius = 10;
    int foodSourceCount = 10;

    // Walls
    int wallThickness = 8;

    // Random walls
    int wallCount = 8;
    int minWallLength = 60;
    int maxWallLength = 180;
    int homeClearance = 40; // no walls closer to the home than this

    // Maze
    int mazeCorridorWidth = 50;    // at least, corridors are stretched to fill the map
    double mazeLoopChance = 0.2;   // for every wall to be removed, 0 leaves only one way to every place

    // Pheromone
    double minPheromone = 0.01;    // weaker pheromone disappears completely
    double pheromoneDeposit = 2.;  // per step, has to last until the ant gets home and others come back along the trail
    double maxPheromone = 10.;     // per cell
    double foodPheromoneEvaporation = 0.008; // share lost per tick
    double homePheromoneEvaporation = 0.001; // share lost per tick
    double homeSmellFading = 0.005;          // share per step of the ant, has to be more than homePheromoneEvaporation

    // What the ant senses
    int sightRadius = 30;
    double trailSector = 60.;      // the ant smells pheromone within this angle from its direction
    double foodAttraction = 100.;
    double initialImpulse = 2.;    // weight of the random direction when leaving home

    // How the ant moves
    double wanderAngle = 30.;      // random deviation of every step
    double searchTurnAngle = 10.;  // random change of the course when there is nothing to follow
    double trailNoiseAngle = 10.;  // random deviation when following a trail
    double lostTrailAngle = 45.;   // random turn after losing a trail
    double directionSmoothing = 0.2; // share of the turn shown per step, 1 shows all the noise

    // How the ant goes around walls
    int wallTurn = 15;             // the ant looks for a way around a wall in steps of this angle
    int wallMemory = 40;           // steps during which the ant keeps turning to the same side
    double leaveWallChance = 0.03; // per touch, otherwise ants would walk along walls forever
    double leaveWallAngle = 90.;

    // Mouse brushes
    int wallBrushRadius = 4;
    int foodBrushRadius = 5;
    int eraserRadius = 10;

    // Time
    double ticksPerSecond = 60.;   // at speed x1
    double minSpeed = 0.25;        // every key press doubles or halves the speed
    double startSpeed = 1.;
    double maxSpeed = 32.;
    double maxFrameTime = 0.1;     // seconds, prevents a jump after the window was frozen or dragged
    double maxUpdateTime = 0.03;   // seconds per frame, a slow computer slows the simulation down but not the window
    double speedMeasureTime = 1.;  // seconds, the real speed in the title is updated this often

    // Colors
    Color backgroundColor = {30, 33, 38}; // also the outline that separates ants
    Color antColor = {245, 245, 245};
    Color antLimbColor = {155, 156, 158};
    Color foodColor = {163, 217, 119};
    Color homeColor = {77, 163, 255};
    Color wallColor = {90, 97, 108};
    Color pheromoneColor = {255, 138, 61};
    Color homePheromoneColor = {150, 90, 220}; // differs from the home, otherwise it would hide the home

    // Sizes on the screen
    int homeCellSize = 7;          // larger than on the map to be visible, odd to stay centered
    int antLength = 8;
    int antWidth = 6;
    double antLimbThickness = 0.8;    // in units of the ant shape, see AntTexture.cpp
    double antOutlineThickness = 0.8;
    int antTextureScale = 2;       // the texture is larger than the ant, so that it stays smooth when rotated
    int antTextureSamples = 4;     // per pixel side, for smooth edges

    // Limits and values that depend on each other

    // Without a map there is nothing to simulate, and with a zero turn ants would look for a way around a wall forever
    constexpr bool sizesArePositive() const {
        return width > 0 && height > 0 && wallTurn > 0 && mazeCorridorWidth > 0;
    }

    // Otherwise the smell would grow away from the home
    constexpr bool homeSmellLeadsHome() const { return homeSmellFading > homePheromoneEvaporation; }
    constexpr bool pheromoneLimitsAreOrdered() const {
        return minPheromone < pheromoneDeposit && pheromoneDeposit <= maxPheromone;
    }
    constexpr bool wallLengthsAreOrdered() const { return minWallLength <= maxWallLength; }
    constexpr bool speedsAreOrdered() const {
        return 0 < minSpeed && minSpeed <= startSpeed && startSpeed <= maxSpeed;
    }
};

// Checks the values above in every build. Application checks the settings it gets with assert, which works only in Debug.
static_assert(Settings().sizesArePositive(), "width, height, wallTurn and mazeCorridorWidth have to be more than 0");
static_assert(Settings().homeSmellLeadsHome(), "homeSmellFading has to be more than homePheromoneEvaporation");
static_assert(Settings().pheromoneLimitsAreOrdered(), "Has to be minPheromone < pheromoneDeposit <= maxPheromone");
static_assert(Settings().wallLengthsAreOrdered(), "minWallLength has to be no more than maxWallLength");
static_assert(Settings().speedsAreOrdered(), "Has to be 0 < minSpeed <= startSpeed <= maxSpeed");


#endif //ANTS_SIMULATION_SETTINGS_H
