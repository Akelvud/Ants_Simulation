#include "Ant.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {
    const double PI = 3.14159265;

    const int SIGHT_RADIUS = 20;
    const double TRAIL_SECTOR = 60.;       // the ant smells pheromone within this angle from its direction
    const double FOOD_ATTRACTION = 100.;
    const double INITIAL_IMPULSE = 2.;     // weight of the random direction when leaving home

    const double WANDER_ANGLE = 30.;       // random deviation of every step
    const double SEARCH_TURN_ANGLE = 10.;  // random change of the course when there is nothing to follow
    const double TRAIL_NOISE_ANGLE = 10.;  // random deviation when following a trail
    const double LOST_TRAIL_ANGLE = 45.;   // random turn after losing a trail

    const int WALL_TURN = 15;              // the ant looks for a way around a wall in steps of this angle
    const int WALL_MEMORY = 40;            // steps during which the ant keeps turning to the same side
    const double LEAVE_WALL_CHANCE = 0.03; // per touch, otherwise ants would walk along walls forever
    const double LEAVE_WALL_ANGLE = 90.;

    const double MAX_DEPOSIT = 6.;         // pheromone left right after finding food
    const double MIN_DEPOSIT = 4.;         // has to last until the ant gets home and others come back along the trail
    const double DEPOSIT_DECREASE = 0.02;  // per step

    const int LOOK_AHEAD_STEPS = 6;        // single steps zigzag, so the ant faces a point further on its path

    // Offsets of the neighbour cells, in 45 degree turns
    const Position NEIGHBOURS[8] = {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};

    int toHeading(int turns) {
        return ((turns % 8) + 8) % 8;
    }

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
    };

    // All cells in sight, from the nearest ring to the farthest
    std::vector<SightCell> buildSight() {
        const int side = 2 * SIGHT_RADIUS + 1;
        std::vector<int> indexes(side * side, -1);
        auto indexOf = [&](int dx, int dy) -> int& {
            return indexes[(dx + SIGHT_RADIUS) * side + dy + SIGHT_RADIUS];
        };

        std::vector<SightCell> cells;
        for (int ring = 1; ring <= SIGHT_RADIUS; ring++) {
            for (int dx = -ring; dx <= ring; dx++) {
                for (int dy = -ring; dy <= ring; dy++) {
                    if (std::max(std::abs(dx), std::abs(dy)) != ring) continue;

                    double share = double(ring - 1) / ring;
                    int previous = indexOf(int(std::lround(dx * share)), int(std::lround(dy * share)));
                    indexOf(dx, dy) = int(cells.size());
                    cells.push_back({dx, dy, previous});
                }
            }
        }
        return cells;
    }

    const std::vector<SightCell> SIGHT = buildSight();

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
                detouring_ = false;
                return;
            }
        }
    }
}

void Ant::searchFood() {
    adjustDirection();
    stepForward();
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

// Goes back along the walked path, and around the walls that were built on it later
void Ant::returnHome() {
    Vector home;
    if (findNearest(CellType::HOME, home)) {
        takeShortcut(home);
    }

    while (!path_.empty() && isWall(path_.back().x, path_.back().y)) {
        path_.pop_back();
        detouring_ = false;
    }
    if (path_.empty()) return;

    if (isNextTo(path_.back()) || rejoinPath()) {
        followPath();
    } else {
        walkToPath();
    }
    leavePheromone();

    if (currentCell() == CellType::HOME) {
        enterHome();
    } else {
        leftHome_ = true;
    }
}

void Ant::followPath() {
    detouring_ = false;
    faceTo(path_[path_.size() > LOOK_AHEAD_STEPS ? path_.size() - 1 - LOOK_AHEAD_STEPS : 0]);

    Vector next = path_.back();
    path_.pop_back();
    x_ = next.x;
    y_ = next.y;
}

// Goes straight to the rest of the path, and along the wall if there is one on the way.
// The ant leaves the wall only closer to the path than it met it, so it can not walk in circles.
void Ant::walkToPath() {
    Vector target = path_.back();
    double distance = std::hypot(target.x - x_, target.y - y_);
    double angle = toAngle({target.x - x_, target.y - y_});

    if (detouring_ && distance < detourDistance_ - 1 && isFree(angle)) {
        detouring_ = false;
    }
    if (!detouring_) {
        Vector step = toUnitVector(angle);
        if (isFree(angle)) {
            direction_ = angle;
            x_ += step.x;
            y_ += step.y;
            return;
        }
        detourDistance_ = distance;
        meetWall(step);
    }
    walkAlongWall();
}

// Remembers the wall that is one step away and chooses the side to go around it
void Ant::meetWall(const Vector& step) {
    int dx = toCell(x_ + step.x) - toCell(x_);
    int dy = toCell(y_ + step.y) - toCell(y_);
    for (int i = 0; i < 8; i++) {
        if (NEIGHBOURS[i].x == dx && NEIGHBOURS[i].y == dy) touchedWall_ = i;
    }
    wallSide_ = rand() % 2 ? 1 : -1;
    detouring_ = true;
}

// One step to the neighbour cell, always touching the wall
void Ant::walkAlongWall() {
    if (!isWallNextTo(touchedWall_)) { // erased
        detouring_ = false;
        return;
    }

    for (int turn = 1; turn < 8; turn++) {
        int heading = toHeading(touchedWall_ + wallSide_ * turn);
        if (isWallNextTo(heading)) continue;

        x_ += NEIGHBOURS[heading].x;
        y_ += NEIGHBOURS[heading].y;
        direction_ = heading * 45.;
        // The previously checked cell is a wall, this is where it is seen from the new place
        touchedWall_ = toHeading(heading - wallSide_ * (heading % 2 == 0 ? 2 : 3));
        return;
    }
}

// Returns to the path if the ant came across it, to the point closest to the home
bool Ant::rejoinPath() {
    for (size_t i = 0; i < path_.size(); i++) {
        if (isNextTo(path_[i]) && !isWall(path_[i].x, path_[i].y)) {
            path_.resize(i + 1);
            return true;
        }
    }
    return false;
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
        direction_ += SEARCH_TURN_ANGLE * randomSignedFraction();
        return;
    }

    followingTrail_ = true;
    direction_ = toAngle(target) + TRAIL_NOISE_ANGLE * randomSignedFraction();
}

// Returns the free direction closest to the desired one. Next to a wall this makes the ant walk along it.
double Ant::avoidWalls(double desired) {
    if (wallMemory_ > 0) wallMemory_--;
    if (isFree(desired)) return desired;

    // The side is kept for a while, otherwise the ant would dither in corners
    bool sideKnown = wallMemory_ > 0;
    if (!sideKnown) wallSide_ = rand() % 2 ? 1 : -1;
    wallMemory_ = WALL_MEMORY;

    for (int turn = WALL_TURN; turn < 360; turn += WALL_TURN) {
        double angle = desired + wallSide_ * turn;
        if (!sideKnown && !isFree(angle) && isFree(desired - wallSide_ * turn)) {
            wallSide_ = -wallSide_;
            angle = desired + wallSide_ * turn;
        }
        if (!isFree(angle)) continue;

        direction_ = angle;
        if (randomFraction() < LEAVE_WALL_CHANCE) {
            direction_ += wallSide_ * LEAVE_WALL_ANGLE * randomFraction();
        }
        return angle;
    }
    return desired;
}

void Ant::faceTo(const Vector& point) {
    if (point.x == x_ && point.y == y_) return;
    direction_ = toAngle({point.x - x_, point.y - y_});
}

void Ant::stepForward() {
    double angle = avoidWalls(direction_ + WANDER_ANGLE * randomSignedFraction());
    if (!isFree(angle)) return; // surrounded by walls

    Vector step = toUnitVector(angle);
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

// Replaces the rest of the path with a straight line to the given offset, if there are no walls on it
void Ant::takeShortcut(const Vector& offset) {
    int steps = int(std::ceil(std::hypot(offset.x, offset.y)));

    std::vector<Vector> line;
    for (int i = steps; i > 0; i--) {
        Vector point = {x_ + offset.x * i / steps, y_ + offset.y * i / steps};
        if (isWall(point.x, point.y)) return;
        line.push_back(point);
    }
    path_ = line;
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

// Is the point in the ant's own cell or in one of the neighbours
bool Ant::isNextTo(const Vector& point) const {
    return std::abs(toCell(point.x) - toCell(x_)) <= 1 && std::abs(toCell(point.y) - toCell(y_)) <= 1;
}

bool Ant::isWallNextTo(int neighbour) const {
    return isWall(x_ + NEIGHBOURS[neighbour].x, y_ + NEIGHBOURS[neighbour].y);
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

// Calls action(x, y, dx, dy) for every cell in sight except the ant's own, cells behind walls are skipped
template <typename Action>
void Ant::forEachCellInSight(Action action) const {
    static const int MAX_CELLS = (2 * SIGHT_RADIUS + 1) * (2 * SIGHT_RADIUS + 1);
    bool blocked[MAX_CELLS];

    for (size_t i = 0; i < SIGHT.size(); i++) {
        const SightCell& cell = SIGHT[i];
        int x = getX() + cell.dx;
        int y = getY() + cell.dy;

        blocked[i] = (cell.previous != -1 && blocked[cell.previous]) || map_->getCellType(x, y) == CellType::WALL;
        if (!blocked[i]) action(x, y, cell.dx, cell.dy);
    }
}
