#ifndef ANTS_SIMULATION_MAPCELL_H
#define ANTS_SIMULATION_MAPCELL_H


enum class CellType { EMPTY, HOME, FOOD, WALL };

// FOOD is left on the way from food and leads to it, HOME is left on the way from the home
enum class PheromoneType { FOOD, HOME };
const int PHEROMONE_TYPE_COUNT = 2;

const double MAX_PHEROMONE = 10.;

class MapCell {
public:
    MapCell();
    CellType getType() const { return type_; }
    void setType(CellType);

    void changePheromone(PheromoneType, double);
    double getPheromone(PheromoneType type) const { return pheromone_[int(type)]; }
private:
    CellType type_;
    double pheromone_[PHEROMONE_TYPE_COUNT] = {};
};


#endif //ANTS_SIMULATION_MAPCELL_H
