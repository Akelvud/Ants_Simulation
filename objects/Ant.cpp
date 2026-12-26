#include "Ant.h"
#include "algorithm"

#define PI 3.14159265

double getAngle(double vx, double vy) {
    double cAngle;
    if (vx == 0 && vy == 0) return 0.;
    cAngle = atan2(vy,vx) * 180. / PI;
    return cAngle;
}

Ant::Ant() {
    x_ = 0;
    y_ = 0;
}

void Ant::chooseDirection() {
    followingTrail_ = 0;
    double randomFraction = (rand() % 1000);
    if (randomFraction != 0) randomFraction /= 1000;
    direction_ = 360.0 * randomFraction;
    double  vx = 2 * cos(direction_ * PI / 180.0);
    double vy = 2 * sin(direction_ * PI / 180.0);

    for (int dx = -20; dx <= 20; dx++) {
        for (int dy = -20; dy <= 20; dy++) {
            if (dx == 0 && dy == 0) continue;
            int x = int(x_) + dx;
            int y = int(y_) + dy;

            double foodAttraction = 0.;
            if (map_->getPointType(x, y) == PointType::FOOD) foodAttraction = 100;
            double pheromone = map_->getPheromone(x, y);
            double distance = sqrt(double(dx * dx) + double(dy * dy));
            double pullX = dx / distance * double(pheromone + foodAttraction);
            double pullY = dy / distance * double(pheromone + foodAttraction);


            vx += pullX;
            vy += pullY;
        }
    }

    if (vx == 0 && vy == 0) {
        double randomFraction = (rand() % 1000);
        if (randomFraction != 0) randomFraction /= 1000;
        direction_ = 360.0 * randomFraction;
    } else {
        direction_ = getAngle(vx, vy);
    }


    homeVisible_ = 0;
}



void Ant::adjustDirection() {
     double vx = 0;
     double vy = 0;

     double nx = cos(direction_ * PI / 180.0);
     double ny = sin(direction_ * PI / 180.0);
     double currentAngle = getAngle(nx,ny);

     double nearestDistance = 100;
     bool foodFound = 0;

     for (int dx = -20; dx <= 20; dx++) {
         for (int dy = -20; dy <= 20; dy++) {
             if (dx == 0 && dy == 0) continue;
             int x = int(x_) + dx;
             int y = int(y_) + dy;

             double distance = sqrt(double(dx * dx) + double(dy * dy));

             if (map_->getPointType(x, y) == PointType::FOOD) {
                if (nearestDistance > distance) {
                    nearestDistance = distance;
                    vx = dx;
                    vy = dy;
                }
                foodFound = 1;
             }
             if (foodFound) continue;
             double pheromone = map_->getPheromone(x, y);
             double pullX = dx / distance * double(pheromone);
             double pullY = dy / distance * double(pheromone);

             double cellAngle = getAngle(dx, dy);

             double smallerAngle = min(currentAngle, cellAngle);
             double largerAngle = max(currentAngle, cellAngle);

             double  angleDifference = min(largerAngle - smallerAngle, smallerAngle + 360. - largerAngle);

             if (angleDifference > 60) continue;

             vx += pullX;
             vy += pullY;
         }
     }
    if (vx == 0 && vy == 0) {
        if (followingTrail_ == 1) {
            double randomFraction = (rand() % 1000);
            if (randomFraction != 0) randomFraction /= 1000;
            if (rand() % 2) randomFraction *= -1;
            direction_ += 45.0 * randomFraction;
            followingTrail_ = 0;
        }
        return;
    }

    followingTrail_ = 1;
    direction_ = getAngle(vx, vy);

    double randomFraction = (rand() % 1000);
    if (randomFraction != 0) randomFraction /= 1000;
    if (rand() % 2) randomFraction *= -1;
    direction_ += 10. * randomFraction;


}
Ant::Ant(int sx, int sy, Map* map) : x_(sx), y_(sy), map_(map) {
    chooseDirection();
}

int Ant::getX() const {return (int)x_;}
int Ant::getY() const {return (int)y_;}

void Ant::move() {

    if (path_.empty()) {
        searching_ = true;
    }
    if (searching_) {
        adjustDirection();

        double newAngle = direction_;

        double randomFraction = (rand() % 1000);
        if (randomFraction != 0) randomFraction /= 1000;
        if (rand() % 2) randomFraction *= -1;

        newAngle += 30.0 * randomFraction;

        if (newAngle >= 360.0) {
            newAngle -= 360.;
        }
        if (newAngle < 0) {
            newAngle += 360;
        }


        x_ = x_ + cos(newAngle * PI / 180.0);
        y_ = y_ + sin(newAngle * PI / 180.0);

        if (x_ < 0 || x_ >= map_->getWidth()) {
            direction_ += 180;
            if (direction_ >= 360) {
                direction_ -= 360;
            }
        }
        if (y_ < 0 || y_ >= map_->getHeight()) {
            direction_ += 180;
            if (direction_ >= 360) {
                direction_ -= 360;
            }
        }

        path_.push_back({x_, y_});

        if (map_->getPointType(int(x_), int(y_)) == PointType::FOOD) {
            map_->deleteFood(int(x_), int(y_));
            searching_ = false;
            pheromoneAmount_ = maxPheromone_;
        } else
        if (map_->getPointType(int(x_), int(y_)) == PointType::HOME) {
            path_.clear();
            if (leftHome_ == 1) {
                chooseDirection();
                homeVisible_ = 0;
            }
        } else {
            leftHome_ = 1;
        }
    } else {

        double nx = 0;
        double ny = 0;

        double vx = 0;
        double vy = 0;
        bool homeFound = 0;
        double nearestDistance = 1000;

        for (int dx = -20; dx <= 20; dx++) {
            for (int dy = -20; dy <= 20; dy++) {
                if (dx == 0 && dy == 0) continue;
                int x = int(x_) + dx;
                int y = int(y_) + dy;

                double distance = sqrt(double(dx * dx) + double(dy * dy));

                if (map_->getPointType(x, y) == PointType::HOME) {
                    if (nearestDistance > distance) {
                        vx = dx;
                        vy = dy;
                    }
                    homeFound = 1;
                    homeVisible_ = 1;
                }
            }
        }

        if (homeVisible_) {
            double  newAngle = getAngle(vx, vy);
            nx = x_ + cos(newAngle * PI / 180.0);
            ny = y_ + sin(newAngle * PI / 180.0);

        } else {
            nx = path_.back().first;
            ny = path_.back().second;
            path_.pop_back();
        }

        if (int(nx) != x_ || int(ny) != y_) {
            map_->addPheromone(int(nx), int(ny), pheromoneAmount_);
            pheromoneAmount_ -= pheromoneStep_;
            pheromoneAmount_ = std::max(pheromoneAmount_, minPheromone_);
            x_ = nx;
            y_ = ny;
        }


        if (map_->getPointType(int(x_), int(y_)) == PointType::HOME) {
            searching_ = true;
            path_.clear();
            leftHome_ = 0;
            homeVisible_ = 0;
            chooseDirection();
        } else {
            leftHome_ = 1;
        }
    }
}



