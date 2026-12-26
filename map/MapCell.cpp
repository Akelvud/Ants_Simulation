#include "MapCell.h"

#include <algorithm>


MapCell::MapCell() {
    type_ = CellType::EMPTY;
}
CellType MapCell::getType() const {
    return type_;
}
void MapCell::setType(CellType type) {
    type_ = type;
}

void MapCell::changePheromone(PheromoneType type, double amount) {
    double& pheromone = pheromone_[int(type)];
    pheromone = std::min(std::max(pheromone + amount, 0.), MAX_PHEROMONE);
}

double MapCell::getPheromone(PheromoneType type) const {
    return pheromone_[int(type)];
}
