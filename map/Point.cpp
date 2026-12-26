#include "Point.h"


Point::Point() {
    type_ = pointType::EMPTY;
}
pointType Point::getType() const {
    return type_;
}
void Point::setType(pointType type) {
    type_ = type;
}

void Point::changePheromone(double a) {
    pheromone += a;
    if (pheromone < 0) pheromone = 0;
    if (pheromone >= MAX_PHEROMONE) pheromone = MAX_PHEROMONE;
}

double Point::getPheromone() const {
    return pheromone;
}