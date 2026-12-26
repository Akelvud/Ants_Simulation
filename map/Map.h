#ifndef ANTS_SIMULATION_MAP_H
#define ANTS_SIMULATION_MAP_H

#include <iostream>
#include <vector>
#include "Point.h"
#include <set>
using namespace std;

typedef pair<int, int> Cell;

class Map {
public:
    Map(int, int);
    pointType getPointType(int, int) const;
    int getWidth() const;
    int getHeight() const;

    void deleteFood(int, int);
    void addPheromone(int, int, double);
    void evaporatePheromone(double);
    double getPheromone(int, int) const;

    const set<Cell>& getHomeCells() const;
    const set<Cell>& getFoodCells() const;
    const set<Cell>& getPheromoneCells() const;
private:
    int width_;
    int height_;
    vector<vector<Point>> pointsMap_;

    // Non-empty cells, so that nobody has to scan the whole map
    set<Cell> homeCells_;
    set<Cell> foodCells_;
    set<Cell> pheromoneCells_;
};


#endif //ANTS_SIMULATION_MAP_H
