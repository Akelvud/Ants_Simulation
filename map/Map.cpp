#include "Map.h"

#include <algorithm>
#include <cstdlib>

namespace {
    const int HOME_RADIUS = 1;
    const int FOOD_RADIUS = 10;
    const int FOOD_SOURCE_COUNT = 10;

    const int WALL_COUNT = 8;
    const int WALL_THICKNESS = 8;
    const int MIN_WALL_LENGTH = 60;
    const int MAX_WALL_LENGTH = 180;
    const int HOME_CLEARANCE = 40; // no walls closer to the home than this

    const double HOME_SMELL_EVAPORATION = 0.003; // per tick, has to be less than HOME_SMELL_FADING of ants
}

bool operator<(const Position& a, const Position& b) {
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}

Map::Map(int width, int height)
    : width_(width), height_(height), cells_(width, std::vector<MapCell>(height)) {
    placeHome();
    placeFood();
    placeWalls();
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

// Random horizontal and vertical walls. They do not replace food.
void Map::placeWalls() {
    for (int i = 0; i < WALL_COUNT; i++) {
        int length = MIN_WALL_LENGTH + rand() % (MAX_WALL_LENGTH - MIN_WALL_LENGTH + 1);
        bool horizontal = rand() % 2 == 0;
        int wallWidth = horizontal ? length : WALL_THICKNESS;
        int wallHeight = horizontal ? WALL_THICKNESS : length;
        int left = rand() % width_;
        int top = rand() % height_;

        for (int x = left; x < left + wallWidth; x++) {
            for (int y = top; y < top + wallHeight; y++) {
                bool nearHome = std::abs(x - width_ / 2) < HOME_CLEARANCE && std::abs(y - height_ / 2) < HOME_CLEARANCE;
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
    placeHome(); // the home stays where it was
}

bool Map::isInside(int x, int y) const {
    return x >= 0 && y >= 0 && x < width_ && y < height_;
}

// The only place that changes cell types, keeps the cell lists up to date
void Map::setCellType(int x, int y, CellType type) {
    if (!isInside(x, y)) return;

    homeCells_.erase({x, y});
    foodCells_.erase({x, y});
    wallCells_.erase({x, y});

    cells_[x][y].setType(type);
    if (type == CellType::HOME) homeCells_.insert({x, y});
    if (type == CellType::FOOD) foodCells_.insert({x, y});
    if (type == CellType::WALL) wallCells_.insert({x, y});
}

CellType Map::getCellType(int x, int y) const {
    return isInside(x, y) ? cells_[x][y].getType() : CellType::WALL;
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
    homeSmellEvaporated_ += HOME_SMELL_EVAPORATION;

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

void Map::leaveHomeSmell(int x, int y, double amount) {
    if (!isInside(x, y) || amount <= getHomeSmell(x, y)) return;
    cells_[x][y].setHomeSmell(amount + homeSmellEvaporated_);
}

double Map::getHomeSmell(int x, int y) const {
    return isInside(x, y) ? std::max(cells_[x][y].getHomeSmell() - homeSmellEvaporated_, 0.) : 0;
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
const std::set<Position>& Map::getPheromoneCells() const {
    return pheromoneCells_;
}
