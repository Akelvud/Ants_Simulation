#include "Map.h"

#include <algorithm>
#include <cstdlib>

bool operator<(const Position& a, const Position& b) {
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}

Map::Map(const Settings* settings)
    : settings_(settings), width_(settings->width), height_(settings->height), cells_(width_ * height_) {
    placeHome();
    placeFood();
    placeWalls();
}

void Map::placeHome() {
    fillCircle(width_ / 2, height_ / 2, settings_->homeRadius, CellType::HOME);
}

void Map::placeFood() {
    for (int i = 0; i < settings_->foodSourceCount; i++) {
        int x = rand() % width_;
        int y = rand() % height_;
        fillCircle(x, y, settings_->foodRadius, CellType::FOOD);
    }
}

// Random horizontal and vertical walls. They do not replace food.
void Map::placeWalls() {
    for (int i = 0; i < settings_->wallCount; i++) {
        int lengthRange = settings_->maxWallLength - settings_->minWallLength;
        int length = settings_->minWallLength + rand() % (lengthRange + 1);
        bool horizontal = rand() % 2 == 0;
        int wallWidth = horizontal ? length : settings_->wallThickness;
        int wallHeight = horizontal ? settings_->wallThickness : length;
        int left = rand() % width_;
        int top = rand() % height_;

        for (int x = left; x < left + wallWidth; x++) {
            for (int y = top; y < top + wallHeight; y++) {
                bool nearHome = std::abs(x - width_ / 2) < settings_->homeClearance
                    && std::abs(y - height_ / 2) < settings_->homeClearance;
                if (!nearHome && getCellType(x, y) == CellType::EMPTY) {
                    setCellType(x, y, CellType::WALL);
                }
            }
        }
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

void Map::paintCircle(int centerX, int centerY, int radius, CellType type) {
    fillCircle(centerX, centerY, radius, type);
}

// The only place that changes cell types, keeps the cell lists up to date
void Map::setCellType(int x, int y, CellType type) {
    if (!isInside(x, y)) return;
    if (getCellType(x, y) == CellType::HOME) return; // nothing replaces the home

    foodCells_.erase({x, y});
    wallCells_.erase({x, y});

    cellAt(x, y).setType(type);
    if (type == CellType::HOME) homeCells_.insert({x, y});
    if (type == CellType::FOOD) foodCells_.insert({x, y});
    if (type == CellType::WALL) wallCells_.insert({x, y});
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

void Map::addPheromone(PheromoneType type, int x, int y, double amount) {
    if (!isInside(x, y)) return;
    MapCell& cell = cellAt(x, y);
    bool wasEmpty = cell.getPheromone(type) == 0;
    cell.setPheromone(type, std::min(cell.getPheromone(type) + amount, settings_->maxPheromone));
    // Cells with pheromone are already in the list
    if (wasEmpty && cell.getPheromone(type) > 0) pheromoneCells_[int(type)].push_back({x, y});
}

void Map::evaporatePheromone(PheromoneType type, double share) {
    std::vector<Position>& positions = pheromoneCells_[int(type)];
    for (size_t i = 0; i < positions.size();) {
        MapCell& cell = cellAt(positions[i].x, positions[i].y);
        cell.setPheromone(type, cell.getPheromone(type) * (1 - share));
        if (cell.getPheromone(type) < settings_->minPheromone) {
            cell.setPheromone(type, 0);
            // The order does not matter, so the last cell takes the free place
            positions[i] = positions.back();
            positions.pop_back();
        } else {
            i++;
        }
    }
}

const std::set<Position>& Map::getHomeCells() const {
    return homeCells_;
}
const std::set<Position>& Map::getFoodCells() const {
    return foodCells_;
}
const std::set<Position>& Map::getWallCells() const {
    return wallCells_;
}
const std::vector<Position>& Map::getPheromoneCells(PheromoneType type) const {
    return pheromoneCells_[int(type)];
}
