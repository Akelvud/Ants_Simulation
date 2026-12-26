#ifndef ANTS_SIMULATION_MAP_H
#define ANTS_SIMULATION_MAP_H

#include <set>
#include <vector>

#include "MapCell.h"

struct Position {
    int x;
    int y;
};

// Order for std::set
bool operator<(const Position&, const Position&);

class Map {
public:
    Map(int, int);
    CellType getCellType(int, int) const; // everything outside the map is a wall
    int getWidth() const;
    int getHeight() const;

    void paintCircle(int, int, int, CellType); // never replaces the home
    void deleteFood(int, int);
    void addPheromone(int, int, double);
    void evaporatePheromone(double);
    double getPheromone(int, int) const;

    // Leads ants with food to the home, a stronger smell replaces a weaker one
    void leaveHomeSmell(int, int, double);
    double getHomeSmell(int, int) const;

    const std::set<Position>& getHomeCells() const;
    const std::set<Position>& getFoodCells() const;
    const std::set<Position>& getWallCells() const;
    const std::set<Position>& getPheromoneCells() const;
private:
    int width_;
    int height_;
    std::vector<std::vector<MapCell>> cells_;

    // Non-empty cells, so that nobody has to scan the whole map
    std::set<Position> homeCells_;
    std::set<Position> foodCells_;
    std::set<Position> wallCells_;
    std::set<Position> pheromoneCells_;

    // How much home smell has evaporated from every cell since the start. Cells store the smell together
    // with the value at that moment, so evaporation does not have to visit all of them.
    double homeSmellEvaporated_ = 0;

    void placeHome();
    void placeFood();
    void placeWalls();
    void fillCircle(int, int, int, CellType);

    bool isInside(int, int) const;
    void setCellType(int, int, CellType);
};


#endif //ANTS_SIMULATION_MAP_H
