#ifndef ANTS_SIMULATION_MAPCELL_H
#define ANTS_SIMULATION_MAPCELL_H


enum PointType{EMPTY = 0, HOME = 1, FOOD = 2};

const double MAX_PHEROMONE = 10.;

class MapCell {
public:
    MapCell();
    PointType getType() const;
    void setType(PointType);

    void changePheromone(double);
    double getPheromone() const;
private:
    PointType type_;
    double pheromone_ = 0;
};


#endif //ANTS_SIMULATION_MAPCELL_H
