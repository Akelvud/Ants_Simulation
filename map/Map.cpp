#include "Map.h"

#include <cstdlib>

namespace {
    const int HOME_RADIUS = 1;
    const int FOOD_RADIUS = 10;
    const int FOOD_SOURCE_COUNT = 10;
}

bool operator<(const Position& a, const Position& b) {
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}

Map::Map(int width, int height)
    : width_(width), height_(height), cells_(width, std::vector<MapCell>(height)) {
    placeHome();
    placeFood();
}

void Map::placeHome() {
    fillCircle(width_ / 2, height_ / 2, HOME_RADIUS, CellType::HOME);
}

void Map::placeFood() {
    for (int i = 0; i < FOOD_SOURCE_COUNT; i++) {
        int x = rand() % width_;
        int y = rand() % height_;
        fillCircle(x, y, FOOD_RADIUS, CellType::FOOD);
    }
}

void Map::fillCircle(int centerX, int centerY, int radius, CellType type) {
    for (int dx = -radius; dx <= radius; dx++) {
        for (int dy = -radius; dy <= radius; dy++) {
            if (dx * dx + dy * dy <= radius * radius) {
                setCellType(centerX + dx, centerY + dy, type);
            }
        }
    }
}

bool Map::isInside(int x, int y) const {
    return x >= 0 && y >= 0 && x < width_ && y < height_;
}

// The only place that changes cell types, keeps the cell lists up to date
void Map::setCellType(int x, int y, CellType type) {
    if (!isInside(x, y)) return;

    homeCells_.erase({x, y});
    foodCells_.erase({x, y});

    cells_[x][y].setType(type);
    if (type == CellType::HOME) homeCells_.insert({x, y});
    if (type == CellType::FOOD) foodCells_.insert({x, y});
}

CellType Map::getCellType(int x, int y) const {
    return isInside(x, y) ? cells_[x][y].getType() : CellType::EMPTY;
}

int Map::getWidth() const {
    return width_;
}
int Map::getHeight() const {
    return height_;
}

void Map::deleteFood(int x, int y) {
    if (getCellType(x, y) == CellType::FOOD) {
        setCellType(x, y, CellType::EMPTY);
    }
}

void Map::addPheromone(int x, int y, double amount) {
    if (!isInside(x, y)) return;
    cells_[x][y].changePheromone(amount);
    pheromoneCells_.insert({x, y});
}

void Map::evaporatePheromone(double amount) {
    for (auto it = pheromoneCells_.begin(); it != pheromoneCells_.end();) {
        MapCell& cell = cells_[it->x][it->y];
        cell.changePheromone(-amount);
        if (cell.getPheromone() == 0) {
            it = pheromoneCells_.erase(it);
        } else {
            ++it;
        }
    }
}

double Map::getPheromone(int x, int y) const {
    return isInside(x, y) ? cells_[x][y].getPheromone() : 0;
}

const std::set<Position>& Map::getHomeCells() const {
    return homeCells_;
}
const std::set<Position>& Map::getFoodCells() const {
    return foodCells_;
}
const std::set<Position>& Map::getPheromoneCells() const {
    return pheromoneCells_;
}
