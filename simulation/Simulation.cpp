#include "Simulation.h"

Simulation::Simulation(const SimulationConfig& config)
    : pheromoneEvaporation_(config.pheromoneEvaporation), map_(config.width, config.height) {
    ants_.reserve(config.antCount);
    for (int i = 0; i < config.antCount; i++) {
        ants_.push_back(Ant(config.width / 2, config.height / 2, &map_));
    }
}

void Simulation::Update() {
    map_.evaporatePheromone(pheromoneEvaporation_);

    for (Ant& ant : ants_) {
        ant.Move();
    }
}

const Map& Simulation::GetMap() const {
    return map_;
}

const std::vector<Ant>& Simulation::GetAnts() const {
    return ants_;
}
