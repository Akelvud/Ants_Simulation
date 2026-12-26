#include "MapCell.h"


MapCell::MapCell() {
    type_ = CellType::EMPTY;
}
CellType MapCell::getType() const {
    return type_;
}
void MapCell::setType(CellType type) {
    type_ = type;
}

void MapCell::changePheromone(double amount) {
    pheromone_ += amount;
    if (pheromone_ < 0) pheromone_ = 0;
    if (pheromone_ >= MAX_PHEROMONE) pheromone_ = MAX_PHEROMONE;
}

double MapCell::getPheromone() const {
    return pheromone_;
}

void MapCell::setHomeSmell(double amount) {
    homeSmell_ = amount;
}

double MapCell::getHomeSmell() const {
    return homeSmell_;
}
