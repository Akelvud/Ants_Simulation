#include "Ant.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <vector>

namespace {
    const double PI = 3.14159265;

    // floor, because a cast would turn -0.5 into 0
    int toCell(double coordinate) {
        return int(std::floor(coordinate));
    }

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

    struct SightCell {
        int dx;
        int dy;
        int previous; // index of the neighbour on the way to the ant, -1 if it is the ant's own cell
        double distance;
        double angle; // degrees, direction from the ant
    };

    // All cells in sight, from the nearest ring to the farthest
    std::vector<SightCell> buildSight(int radius) {
        const int side = 2 * radius + 1;
        std::vector<int> indexes(side * side, -1);
        auto indexOf = [&](int dx, int dy) -> int& {
            return indexes[(dx + radius) * side + dy + radius];
        };

        std::vector<SightCell> cells;
        for (int ring = 1; ring <= radius; ring++) {
            for (int dx = -ring; dx <= ring; dx++) {
                for (int dy = -ring; dy <= ring; dy++) {
                    if (std::max(std::abs(dx), std::abs(dy)) != ring) continue;

                    double share = double(ring - 1) / ring;
                    int previous = indexOf(int(std::lround(dx * share)), int(std::lround(dy * share)));
                    indexOf(dx, dy) = int(cells.size());
                    double distance = sqrt(double(dx * dx + dy * dy));
                    cells.push_back({dx, dy, previous, distance, toAngle({double(dx), double(dy)})});
                }
            }
        }
        return cells;
    }

    // Built once per radius, so that ants do not repeat the math
    const std::vector<SightCell>& getSight(int radius) {
        static std::map<int, std::vector<SightCell>> sights;
        std::vector<SightCell>& sight = sights[radius];
        if (sight.empty()) sight = buildSight(radius);
        return sight;
    }

    double angleBetween(double a, double b) {
        double smaller = std::min(a, b);
        double larger = std::max(a, b);
        return std::min(larger - smaller, smaller + 360. - larger);
    }
}

Ant::Ant(int x, int y, Map* map, const Settings* settings)
    : map_(map), settings_(settings), x_(x), y_(y), homeSmell_(settings->pheromoneDeposit) {
    chooseDirection();
    smoothDirection_ = direction_;
}

int Ant::getX() const {return (int)x_;}
int Ant::getY() const {return (int)y_;}
double Ant::getExactX() const {return x_;}
double Ant::getExactY() const {return y_;}
double Ant::getSmoothDirection() const {return smoothDirection_;}

void Ant::move() {
    if (state_ == State::SEARCHING) {
        searchFood();
    } else {
        returnHome();
    }
    updateSmoothDirection();
}

void Ant::leaveWall() {
    if (!isWall(x_, y_)) return;

    int cellX = getX();
    int cellY = getY();
    int maxDistance = std::max(map_->getWidth(), map_->getHeight());
    for (int distance = 1; distance < maxDistance; distance++) {
        for (int dx = -distance; dx <= distance; dx++) {
            for (int dy = -distance; dy <= distance; dy++) {
                if (std::max(std::abs(dx), std::abs(dy)) != distance || isWall(cellX + dx, cellY + dy)) continue;

                x_ = cellX + dx + 0.5;
                y_ = cellY + dy + 0.5;
                return;
            }
        }
    }
}

void Ant::searchFood() {
    adjustDirection(CellType::FOOD, PheromoneType::FOOD);

    int previousX = getX();
    int previousY = getY();
    stepForward();
    // A diagonal step may end in the same cell, it should not get pheromone twice
    if (getX() != previousX || getY() != previousY) leaveHomeSmell();

    CellType cell = currentCell();
    if (cell == CellType::FOOD) {
        pickUpFood();
    } else if (cell == CellType::HOME) {
        homeSmell_ = settings_->pheromoneDeposit;
        if (leftHome_) chooseDirection(); // once per visit
        leftHome_ = false;
    } else {
        leftHome_ = true;
    }
}

void Ant::returnHome() {
    adjustDirection(CellType::HOME, PheromoneType::HOME);

    int previousX = getX();
    int previousY = getY();
    stepForward();
    // A diagonal step may end in the same cell, it should not get pheromone twice
    if (getX() != previousX || getY() != previousY) leavePheromone();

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
    direction_ = toAngle({settings_->initialImpulse * impulse.x + attraction.x,
                          settings_->initialImpulse * impulse.y + attraction.y});
}

// Goes to the nearest goal in sight or follows the trail that leads to it
void Ant::adjustDirection(CellType goal, PheromoneType trail) {
    Vector target = findTarget(goal, trail);
    if (target.x == 0 && target.y == 0) {
        if (followingTrail_) {
            direction_ += settings_->lostTrailAngle * randomSignedFraction();
            followingTrail_ = false;
        }
        direction_ += settings_->searchTurnAngle * randomSignedFraction();
        return;
    }

    followingTrail_ = true;
    direction_ = toAngle(target) + settings_->trailNoiseAngle * randomSignedFraction();
}

// Returns the free direction closest to the desired one. Next to a wall this makes the ant walk along it.
double Ant::avoidWalls(double desired) {
    if (wallMemory_ > 0) wallMemory_--;
    if (isFree(desired)) return desired;

    // The side is kept for a while, otherwise the ant would dither in corners
    bool sideKnown = wallMemory_ > 0;
    if (!sideKnown) wallSide_ = rand() % 2 ? 1 : -1;
    wallMemory_ = settings_->wallMemory;

    for (int turn = settings_->wallTurn; turn < 360; turn += settings_->wallTurn) {
        double angle = desired + wallSide_ * turn;
        if (!sideKnown && !isFree(angle) && isFree(desired - wallSide_ * turn)) {
            wallSide_ = -wallSide_;
            angle = desired + wallSide_ * turn;
        }
        if (!isFree(angle)) continue;

        direction_ = angle;
        if (randomFraction() < settings_->leaveWallChance) {
            direction_ += wallSide_ * settings_->leaveWallAngle * randomFraction();
        }
        return angle;
    }
    return desired;
}

void Ant::stepForward() {
    double angle = avoidWalls(direction_ + settings_->wanderAngle * randomSignedFraction());
    if (!isFree(angle)) return; // surrounded by walls

    Vector step = toUnitVector(angle);
    x_ += step.x;
    y_ += step.y;
}

void Ant::pickUpFood() {
    map_->deleteFood(getX(), getY());
    state_ = State::RETURNING;
    followingTrail_ = false;
    direction_ += 180.;
}

void Ant::enterHome() {
    state_ = State::SEARCHING;
    homeSmell_ = settings_->pheromoneDeposit;
    leftHome_ = false;
    chooseDirection();
}

void Ant::leavePheromone() {
    map_->addPheromone(PheromoneType::FOOD, getX(), getY(), settings_->pheromoneDeposit);
}

void Ant::leaveHomeSmell() {
    map_->addPheromone(PheromoneType::HOME, getX(), getY(), homeSmell_);
    homeSmell_ -= homeSmell_ * settings_->homeSmellFading;
}

void Ant::updateSmoothDirection() {
    // The remainder is the shortest turn, from -180 to 180
    smoothDirection_ += std::remainder(direction_ - smoothDirection_, 360.) * settings_->directionSmoothing;
}

CellType Ant::currentCell() const {
    return map_->getCellType(getX(), getY());
}

bool Ant::isWall(double x, double y) const {
    return map_->getCellType(toCell(x), toCell(y)) == CellType::WALL;
}

// Can the ant make a step in this direction
bool Ant::isFree(double angle) const {
    Vector step = toUnitVector(angle);
    return !isWall(x_ + step.x, y_ + step.y);
}

// Pull of all food and pheromone in sight
Vector Ant::sumAttraction() const {
    Vector sum = {0, 0};
    forEachCellInSight([&](const MapCell& cell, const SightCell& sight) {
        double attraction = cell.getPheromone(PheromoneType::FOOD);
        if (cell.getType() == CellType::FOOD) attraction += settings_->foodAttraction;
        if (attraction == 0) return;

        sum.x += sight.dx / sight.distance * attraction;
        sum.y += sight.dy / sight.distance * attraction;
    });
    return sum;
}

// Offset to the nearest goal in sight. Without a goal, pull of the pheromone in front of the ant, zero if there is none.
// Far cells pull more, so that ants cut corners and trails straighten.
Vector Ant::findTarget(CellType goal, PheromoneType trail) const {
    double currentAngle = toAngle(toUnitVector(direction_)); // to the range of atan2

    bool goalFound = false;
    double nearest = 0;
    Vector goalOffset = {0, 0};
    Vector pullSum = {0, 0};
    forEachCellInSight([&](const MapCell& cell, const SightCell& sight) {
        if (cell.getType() == goal && (!goalFound || sight.distance < nearest)) {
            goalFound = true;
            nearest = sight.distance;
            goalOffset = {double(sight.dx), double(sight.dy)};
        }
        if (goalFound) return; // the trail does not matter anymore

        double pheromone = cell.getPheromone(trail);
        if (pheromone == 0) return;
        if (angleBetween(currentAngle, sight.angle) > settings_->trailSector) return;

        double pull = pheromone * sight.distance * sight.distance;
        pullSum.x += sight.dx / sight.distance * pull;
        pullSum.y += sight.dy / sight.distance * pull;
    });
    return goalFound ? goalOffset : pullSum;
}

// Calls action(mapCell, sightCell) for every cell in sight except the ant's own, cells behind walls are skipped
template <typename Action>
void Ant::forEachCellInSight(Action action) const {
    const std::vector<SightCell>& cells = getSight(settings_->sightRadius);
    std::vector<char> blocked(cells.size()); // not bool, which is packed into bits and slower

    int antX = getX();
    int antY = getY();
    for (size_t i = 0; i < cells.size(); i++) {
        const SightCell& sight = cells[i];
        blocked[i] = sight.previous != -1 && blocked[sight.previous];
        if (blocked[i]) continue;

        const MapCell* cell = map_->findCell(antX + sight.dx, antY + sight.dy);
        blocked[i] = cell == nullptr || cell->getType() == CellType::WALL;
        if (!blocked[i]) action(*cell, sight);
    }
}
