#ifndef ANTS_SIMULATION_MAP_H
#define ANTS_SIMULATION_MAP_H

#include <set>
#include <vector>

#include "MapCell.h"
#include "../Settings.h"

struct Position {
    int x;
    int y;
};

// Order for std::set
bool operator<(const Position&, const Position&);

class Map {
public:
    explicit Map(const Settings*); // the settings have to outlive the map

    // Called for every cell an ant sees, so they are defined here to be inlined
    const MapCell* findCell(int x, int y) const { // nullptr outside the map
        return isInside(x, y) ? &cells_[y * width_ + x] : nullptr;
    }
    CellType getCellType(int x, int y) const { // everything outside the map is a wall
        const MapCell* cell = findCell(x, y);
        return cell != nullptr ? cell->getType() : CellType::WALL;
    }
    double getPheromone(PheromoneType type, int x, int y) const {
        const MapCell* cell = findCell(x, y);
        return cell != nullptr ? cell->getPheromone(type) : 0;
    }

    int getWidth() const;
    int getHeight() const;

    void paintCircle(int centerX, int centerY, int radius, CellType type); // never replaces the home
    void deleteFood(int x, int y);
    void addPheromone(PheromoneType type, int x, int y, double amount);
    void evaporatePheromone(PheromoneType type, double share); // share of the current amount, from 0 to 1

    const std::set<Position>& getHomeCells() const;
    const std::set<Position>& getFoodCells() const;
    const std::set<Position>& getWallCells() const;
    const std::vector<Position>& getPheromoneCells(PheromoneType) const; // in no particular order
private:
    const Settings* settings_;
    int width_;
    int height_;
    std::vector<MapCell> cells_; // row by row

    // Non-empty cells, so that nobody has to scan the whole map
    std::set<Position> homeCells_;
    std::set<Position> foodCells_;
    std::set<Position> wallCells_;
    std::vector<Position> pheromoneCells_[PHEROMONE_TYPE_COUNT];

    void placeHome();
    void placeRandomFood();
    void placeRandomWalls();
    void placeMaze(); // with food
    void fillRectangle(int left, int top, int width, int height, CellType type);
    void fillCircle(int centerX, int centerY, int radius, CellType type);

    bool isInside(int x, int y) const {
        return x >= 0 && y >= 0 && x < width_ && y < height_;
    }
    MapCell& cellAt(int x, int y) { // only inside the map
        return cells_[y * width_ + x];
    }
    void setCellType(int x, int y, CellType type);
};


#endif //ANTS_SIMULATION_MAP_H
