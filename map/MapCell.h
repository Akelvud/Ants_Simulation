#ifndef ANTS_SIMULATION_MAPCELL_H
#define ANTS_SIMULATION_MAPCELL_H


enum class CellType { EMPTY, HOME, FOOD, WALL };

const double MAX_PHEROMONE = 10.;

class MapCell {
public:
    MapCell();
    CellType getType() const;
    void setType(CellType);

    void changePheromone(double);
    double getPheromone() const;

    void setHomeSmell(double);
    double getHomeSmell() const;
private:
    CellType type_;
    double pheromone_ = 0;
    double homeSmell_ = 0;
};


#endif //ANTS_SIMULATION_MAPCELL_H
