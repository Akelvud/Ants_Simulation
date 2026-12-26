#include "MapCell.h"


MapCell::MapCell() {
    type_ = PointType::EMPTY;
}
PointType MapCell::getType() const {
    return type_;
}
void MapCell::setType(PointType type) {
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