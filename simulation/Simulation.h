#ifndef ANTS_SIMULATION_SIMULATION_H
#define ANTS_SIMULATION_SIMULATION_H

#include <vector>

#include "../Settings.h"
#include "../map/Map.h"
#include "../objects/Ant.h"

// Model: owns the map and the ants, knows nothing about drawing
class Simulation {
public:
    explicit Simulation(const Settings*); // the settings have to outlive the simulation

    // Ants keep a pointer to map_, so the simulation must stay in place
    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    void update();
    void spawnAnts(int count); // new ants come out of the home

    // Draws a line with a round brush: FOOD and WALL add, EMPTY erases
    void paint(const Position& from, const Position& to, CellType type);

    const Map& getMap() const;
    const std::vector<Ant>& getAnts() const;
private:
    const Settings* settings_;
    Map map_;
    std::vector<Ant> ants_;
};


#endif //ANTS_SIMULATION_SIMULATION_H
