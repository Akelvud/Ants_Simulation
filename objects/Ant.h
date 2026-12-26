#ifndef ANTS_SIMULATION_ANT_H
#define ANTS_SIMULATION_ANT_H

#include <vector>
#include "../map/Map.h"

struct Vector {
    double x;
    double y;
};

class Ant {
public:
    Ant(int, int, Map*);
    int getX() const;
    int getY() const;
    double getDirection() const; // degrees, 0 is right, 90 is down

    void move();
    void leaveWall(); // moves the ant out if a wall was built over it

private:
    enum class State { SEARCHING, RETURNING };

    Map* map_;
    double x_;
    double y_;
    double direction_ = 0; // degrees
    State state_ = State::SEARCHING;
    bool leftHome_ = false;
    bool followingTrail_ = false;
    int wallSide_ = 1;    // which way the ant turned at the last wall, 1 or -1
    int wallMemory_ = 0;  // how many steps it keeps to that side
    bool detouring_ = false;    // walking along a wall that was built across the path
    int touchedWall_ = 0;       // where that wall is, an index in NEIGHBOURS
    double detourDistance_ = 0; // to the path, at the point where the ant met the wall
    double pheromoneAmount_ = 0;
    std::vector<Vector> path_;

    // One step in each state
    void searchFood();
    void returnHome();

    // Going back
    void followPath();
    void walkToPath();
    void walkAlongWall();
    void meetWall(const Vector&);
    bool rejoinPath();

    // Choosing where to go
    void chooseDirection();
    void adjustDirection();
    double avoidWalls(double);
    void faceTo(const Vector&);

    // Actions
    void stepForward();
    void pickUpFood();
    void enterHome();
    void leavePheromone();
    void takeShortcut(const Vector&);

    // What the ant senses around, walls block everything
    CellType currentCell() const;
    bool isWall(double, double) const;
    bool isFree(double) const;
    bool isNextTo(const Vector&) const;
    bool isWallNextTo(int) const;
    bool findNearest(CellType, Vector&) const;
    Vector sumAttraction() const;
    Vector sumTrailAhead() const;

    template <typename Action>
    void forEachCellInSight(Action) const;
};


#endif //ANTS_SIMULATION_ANT_H
