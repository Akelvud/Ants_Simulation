#ifndef ANTS_SIMULATION_ANT_H
#define ANTS_SIMULATION_ANT_H

#include <vector>
#include <iostream>
#include "../map/Map.h"
#include <cmath>

using namespace std;

class Ant {
public:
    Ant();
    Ant(int, int, Map*);
    int getX() const;
    int getY() const;

    void move();

private:
    Map* map_;
    double x_;
    double y_;
    double direction_ = 0;
    bool searching_ = 1;
    bool leftHome_ = 0;
    bool homeVisible_ = 0;
    bool followingTrail_ = 0;
    double pheromoneAmount_ = 1.;
    double minPheromone_ = 1.;
    double maxPheromone_ = 2.;
    double pheromoneStep_ = 0.02;
    vector<pair<double, double> > path_;

    void chooseDirection();
    void adjustDirection();
};


#endif //ANTS_SIMULATION_ANT_H
