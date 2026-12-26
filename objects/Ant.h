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

private:
    enum class State { SEARCHING, RETURNING };

    Map* map_;
    double x_;
    double y_;
    double direction_ = 0; // degrees
    State state_ = State::SEARCHING;
    bool leftHome_ = false;
    bool followingTrail_ = false;
    double pheromoneAmount_ = 0;
    std::vector<Vector> path_;

    // One step in each state
    void searchFood();
    void returnHome();

    // Choosing where to go
    void chooseDirection();
    void adjustDirection();
    void turnBackAtBorder();
    void turnAround();
    void faceTo(const Vector&);

    // Actions
    void stepForward();
    void pickUpFood();
    void enterHome();
    void leavePheromone();
    Vector nextStepHome();

    // What the ant sees around
    CellType currentCell() const;
    bool findNearest(CellType, Vector&) const;
    Vector sumAttraction() const;
    Vector sumTrailAhead() const;

    template <typename Action>
    void forEachCellInSight(Action) const;
};


#endif //ANTS_SIMULATION_ANT_H
