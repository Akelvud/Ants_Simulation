#ifndef ANTS_SIMULATION_MAP_H
#define ANTS_SIMULATION_MAP_H

#include <iostream>
#include <vector>
#include "MapCell.h"
#include <set>
using namespace std;

typedef pair<int, int> Position;

class Map {
public:
    Map(int, int);
    PointType getPointType(int, int) const;
    int getWidth() const;
    int getHeight() const;

    void deleteFood(int, int);
    void addPheromone(int, int, double);
    void evaporatePheromone(double);
    double getPheromone(int, int) const;

    const set<Position>& getHomeCells() const;
    const set<Position>& getFoodCells() const;
    const set<Position>& getPheromoneCells() const;
private:
    int width_;
    int height_;
    vector<vector<MapCell>> cells_;

    // Non-empty cells, so that nobody has to scan the whole map
    set<Position> homeCells_;
    set<Position> foodCells_;
    set<Position> pheromoneCells_;
};


#endif //ANTS_SIMULATION_MAP_H
