#ifndef ANTS_SIMULATION_SIMULATION_H
#define ANTS_SIMULATION_SIMULATION_H

#include <vector>

#include "../map/Map.h"
#include "../objects/Ant.h"

struct SimulationConfig {
    int width = 900;
    int height = 600;
    int antCount = 100;
    double foodPheromoneEvaporation = 0.008; // share lost per tick
    double homePheromoneEvaporation = 0.001;
};

// Model: owns the map and the ants, knows nothing about drawing
class Simulation {
public:
    explicit Simulation(const SimulationConfig&);

    // Ants keep a pointer to map_, so the simulation must stay in place
    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    void update();

    // Draws a line with a round brush: FOOD and WALL add, EMPTY erases
    void paint(const Position& from, const Position& to, CellType);

    const Map& getMap() const;
    const std::vector<Ant>& getAnts() const;
private:
    double foodPheromoneEvaporation_;
    double homePheromoneEvaporation_;
    Map map_;
    std::vector<Ant> ants_;
};


#endif //ANTS_SIMULATION_SIMULATION_H
