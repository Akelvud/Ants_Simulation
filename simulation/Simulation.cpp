#include "Simulation.h"

#include <algorithm>
#include <cstdlib>

namespace {
    int brushRadius(const Settings& settings, CellType type) {
        if (type == CellType::WALL) return settings.wallBrushRadius;
        if (type == CellType::FOOD) return settings.foodBrushRadius;
        return settings.eraserRadius;
    }
}

Simulation::Simulation(const Settings* settings) : settings_(settings), map_(settings) {
    ants_.reserve(settings_->antCount);
    spawnAnts(settings_->antCount);
}

void Simulation::update() {
    map_.evaporatePheromone(PheromoneType::FOOD, settings_->foodPheromoneEvaporation);
    map_.evaporatePheromone(PheromoneType::HOME, settings_->homePheromoneEvaporation);

    for (Ant& ant : ants_) {
        ant.move();
    }
}

void Simulation::spawnAnts(int count) {
    for (int i = 0; i < count; i++) {
        ants_.push_back(Ant(settings_->width / 2, settings_->height / 2, &map_, settings_));
    }
}

void Simulation::paint(const Position& from, const Position& to, CellType type) {
    int radius = brushRadius(*settings_, type);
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
