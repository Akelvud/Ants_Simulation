#include "Ant.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {
    const double PI = 3.14159265;

    const int SIGHT_RADIUS = 20;
    const double TRAIL_SECTOR = 60.;       // the ant smells pheromone within this angle from its direction
    const double FOOD_ATTRACTION = 100.;
    const double INITIAL_IMPULSE = 2.;     // weight of the random direction when leaving home

    const double WANDER_ANGLE = 30.;       // random deviation of every step
    const double TRAIL_NOISE_ANGLE = 10.;  // random deviation when following a trail
    const double LOST_TRAIL_ANGLE = 45.;   // random turn after losing a trail

    const double MAX_DEPOSIT = 2.;         // pheromone left right after finding food
    const double MIN_DEPOSIT = 1.;
    const double DEPOSIT_DECREASE = 0.02;  // per step

    const int LOOK_AHEAD_STEPS = 6;        // single steps zigzag, so the ant faces a point further on its path

    // [0, 1)
    double randomFraction() {
        return (rand() % 1000) / 1000.;
    }

    // (-1, 1)
    double randomSignedFraction() {
        double fraction = randomFraction();
        return rand() % 2 ? -fraction : fraction;
    }

    double toAngle(const Vector& v) {
        if (v.x == 0 && v.y == 0) return 0.;
        return atan2(v.y, v.x) * 180. / PI;
    }

    Vector toUnitVector(double angle) {
        return {cos(angle * PI / 180.), sin(angle * PI / 180.)};
    }

    double angleBetween(double a, double b) {
        double smaller = std::min(a, b);
        double larger = std::max(a, b);
        return std::min(larger - smaller, smaller + 360. - larger);
    }
}

Ant::Ant(int x, int y, Map* map) : map_(map), x_(x), y_(y) {
    chooseDirection();
}

int Ant::getX() const {return (int)x_;}
int Ant::getY() const {return (int)y_;}
double Ant::getDirection() const {return direction_;}

void Ant::move() {
    if (path_.empty()) {
        state_ = State::SEARCHING;
    }

    if (state_ == State::SEARCHING) {
        searchFood();
    } else {
        returnHome();
    }
}

void Ant::searchFood() {
    adjustDirection();
    stepForward();
    turnBackAtBorder();
    path_.push_back({x_, y_});

    CellType cell = currentCell();
    if (cell == CellType::FOOD) {
        pickUpFood();
    } else if (cell == CellType::HOME) {
        path_.clear();
        if (leftHome_) chooseDirection();
    } else {
        leftHome_ = true;
    }
}

void Ant::returnHome() {
    Vector next = nextStepHome();
    x_ = next.x;
    y_ = next.y;
    leavePheromone();

    if (currentCell() == CellType::HOME) {
        enterHome();
    } else {
        leftHome_ = true;
    }
}

void Ant::chooseDirection() {
    followingTrail_ = false;

    Vector impulse = toUnitVector(360. * randomFraction());
    Vector attraction = sumAttraction();
    direction_ = toAngle({INITIAL_IMPULSE * impulse.x + attraction.x,
                          INITIAL_IMPULSE * impulse.y + attraction.y});
}

void Ant::adjustDirection() {
    Vector target;
    if (!findNearest(CellType::FOOD, target)) {
        target = sumTrailAhead();
    }

    if (target.x == 0 && target.y == 0) {
        if (followingTrail_) {
            direction_ += LOST_TRAIL_ANGLE * randomSignedFraction();
            followingTrail_ = false;
        }
        return;
    }

    followingTrail_ = true;
    direction_ = toAngle(target) + TRAIL_NOISE_ANGLE * randomSignedFraction();
}

void Ant::turnBackAtBorder() {
    if (x_ < 0 || x_ >= map_->getWidth()) turnAround();
    if (y_ < 0 || y_ >= map_->getHeight()) turnAround();
}

void Ant::turnAround() {
    direction_ += 180.;
    if (direction_ >= 360.) direction_ -= 360.;
}

void Ant::faceTo(const Vector& point) {
    if (point.x == x_ && point.y == y_) return;
    direction_ = toAngle({point.x - x_, point.y - y_});
}

void Ant::stepForward() {
    Vector step = toUnitVector(direction_ + WANDER_ANGLE * randomSignedFraction());
    x_ += step.x;
    y_ += step.y;
}

void Ant::pickUpFood() {
    map_->deleteFood(getX(), getY());
    state_ = State::RETURNING;
    pheromoneAmount_ = MAX_DEPOSIT;
}

void Ant::enterHome() {
    state_ = State::SEARCHING;
    path_.clear();
    leftHome_ = false;
    chooseDirection();
}

void Ant::leavePheromone() {
    map_->addPheromone(getX(), getY(), pheromoneAmount_);
    pheromoneAmount_ = std::max(pheromoneAmount_ - DEPOSIT_DECREASE, MIN_DEPOSIT);
}

// Goes straight to the home if it is in sight, otherwise back along the walked path
Vector Ant::nextStepHome() {
    Vector home;
    if (findNearest(CellType::HOME, home)) {
        direction_ = toAngle(home);
        Vector step = toUnitVector(direction_);
        return {x_ + step.x, y_ + step.y};
    }

    faceTo(path_[path_.size() > LOOK_AHEAD_STEPS ? path_.size() - 1 - LOOK_AHEAD_STEPS : 0]);

    Vector previous = path_.back();
    path_.pop_back();
    return previous;
}

CellType Ant::currentCell() const {
    return map_->getCellType(getX(), getY());
}

// Writes the offset from the ant to the nearest cell of the given type
bool Ant::findNearest(CellType type, Vector& offset) const {
    int nearest = -1; // squared distance
    forEachCellInSight([&](int x, int y, int dx, int dy) {
        if (map_->getCellType(x, y) != type) return;

        int distance = dx * dx + dy * dy;
        if (nearest == -1 || distance < nearest) {
            nearest = distance;
            offset = {double(dx), double(dy)};
        }
    });
    return nearest != -1;
}

// Pull of all food and pheromone in sight
Vector Ant::sumAttraction() const {
    Vector sum = {0, 0};
    forEachCellInSight([&](int x, int y, int dx, int dy) {
        double attraction = map_->getPheromone(x, y);
        if (map_->getCellType(x, y) == CellType::FOOD) attraction += FOOD_ATTRACTION;
        if (attraction == 0) return;

        double distance = sqrt(double(dx * dx + dy * dy));
        sum.x += dx / distance * attraction;
        sum.y += dy / distance * attraction;
    });
    return sum;
}

// Pull of the pheromone in front of the ant
Vector Ant::sumTrailAhead() const {
    double currentAngle = toAngle(toUnitVector(direction_)); // to the range of atan2

    Vector sum = {0, 0};
    forEachCellInSight([&](int x, int y, int dx, int dy) {
        double pheromone = map_->getPheromone(x, y);
        if (pheromone == 0) return;
        if (angleBetween(currentAngle, toAngle({double(dx), double(dy)})) > TRAIL_SECTOR) return;

        double distance = sqrt(double(dx * dx + dy * dy));
        sum.x += dx / distance * pheromone;
        sum.y += dy / distance * pheromone;
    });
    return sum;
}

// Calls action(x, y, dx, dy) for every cell in sight except the ant's own
template <typename Action>
void Ant::forEachCellInSight(Action action) const {
    for (int dx = -SIGHT_RADIUS; dx <= SIGHT_RADIUS; dx++) {
        for (int dy = -SIGHT_RADIUS; dy <= SIGHT_RADIUS; dy++) {
            if (dx == 0 && dy == 0) continue;
            action(getX() + dx, getY() + dy, dx, dy);
        }
    }
}
