#ifndef ANTS_SIMULATION_ANT_H
#define ANTS_SIMULATION_ANT_H

#include <vector>
#include "../Settings.h"
#include "../map/Map.h"

struct Vector {
    double x;
    double y;
};

class Ant {
public:
    Ant(int, int, Map*, const Settings*);
    int getX() const;
    int getY() const;

    // For drawing only
    double getExactX() const;
    double getExactY() const;
    double getSmoothDirection() const; // degrees, 0 is right, 90 is down

    void move();
    void leaveWall(); // moves the ant out if a wall was built over it

private:
    enum class State { SEARCHING, RETURNING };

    Map* map_;
    const Settings* settings_;
    double x_;
    double y_;
    double direction_ = 0; // degrees
    double smoothDirection_ = 0; // follows direction_ without its noise, does not affect the movement
    State state_ = State::SEARCHING;
    bool leftHome_ = false;
    bool followingTrail_ = false;
    int wallSide_ = 1;    // which way the ant turned at the last wall, 1 or -1
    int wallMemory_ = 0;  // how many steps it keeps to that side
    double homeSmell_; // left while searching, weaker with every step from the home

    // One step in each state
    void searchFood();
    void returnHome();

    // Choosing where to go
    void chooseDirection();
    void adjustDirection(CellType, PheromoneType);
    double avoidWalls(double);

    // Actions
    bool stepForward();
    void pickUpFood();
    void enterHome();
    void leavePheromone();
    void leaveHomeSmell();
    void updateSmoothDirection();

    // What the ant senses around, walls block everything
    CellType currentCell() const;
    bool isWall(double, double) const;
    bool isFree(double) const;
    Vector sumAttraction() const;
    Vector findTarget(CellType, PheromoneType) const;

    template <typename Action>
    void forEachCellInSight(Action) const;
};


#endif //ANTS_SIMULATION_ANT_H
