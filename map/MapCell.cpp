#include "MapCell.h"


MapCell::MapCell() {
    type_ = CellType::EMPTY;
}
void MapCell::setType(CellType type) {
    type_ = type;
}

void MapCell::setPheromone(PheromoneType type, double amount) {
    pheromone_[int(type)] = amount;
}
