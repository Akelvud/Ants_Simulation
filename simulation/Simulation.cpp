#include "Simulation.h"

#include <algorithm>
#include <cstdlib>

namespace {
    const int WALL_BRUSH_RADIUS = 4;
    const int FOOD_BRUSH_RADIUS = 5;
    const int ERASER_RADIUS = 10;

    int brushRadius(CellType type) {
        if (type == CellType::WALL) return WALL_BRUSH_RADIUS;
        if (type == CellType::FOOD) return FOOD_BRUSH_RADIUS;
        return ERASER_RADIUS;
    }
}

Simulation::Simulation(const SimulationConfig& config)
    : foodPheromoneEvaporation_(config.foodPheromoneEvaporation),
      homePheromoneEvaporation_(config.homePheromoneEvaporation),
      map_(config.width, config.height) {
    ants_.reserve(config.antCount);
    for (int i = 0; i < config.antCount; i++) {
        ants_.push_back(Ant(config.width / 2, config.height / 2, &map_));
    }
}

void Simulation::update() {
    map_.evaporatePheromone(PheromoneType::FOOD, foodPheromoneEvaporation_);
    map_.evaporatePheromone(PheromoneType::HOME, homePheromoneEvaporation_);

    for (Ant& ant : ants_) {
        ant.move();
    }
}

void Simulation::paint(const Position& from, const Position& to, CellType type) {
    int radius = brushRadius(type);
    int dx = to.x - from.x;
    int dy = to.y - from.y;
    int steps = std::max(1, std::max(std::abs(dx), std::abs(dy)));
    for (int i = 0; i <= steps; i++) {
        map_.paintCircle(from.x + dx * i / steps, from.y + dy * i / steps, radius, type);
    }

    if (type == CellType::WALL) {
        for (Ant& ant : ants_) {
            ant.leaveWall();
        }
    }
}

const Map& Simulation::getMap() const {
    return map_;
}

const std::vector<Ant>& Simulation::getAnts() const {
    return ants_;
}
