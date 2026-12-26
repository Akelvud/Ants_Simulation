#ifndef ANTS_SIMULATION_VISUALIZER_H
#define ANTS_SIMULATION_VISUALIZER_H

#include <SDL.h>
#include <string>

#include "Color.h"
#include "../simulation/Simulation.h"

// View: draws the current state of the simulation and never changes it
class Visualizer {
public:
    Visualizer(int, int);
    ~Visualizer();

    Visualizer(const Visualizer&) = delete;
    Visualizer& operator=(const Visualizer&) = delete;

    bool init();
    void draw(const Simulation&);
    void setTitle(const std::string&);
private:
    int width_;
    int height_;

    SDL_Window* window_ = NULL;
    SDL_Renderer* renderer_ = NULL;

    void drawPheromone(const Map&);
    void drawAnts(const std::vector<Ant>&);
    void drawCells(const std::set<Position>&, const Color&);
    void setColor(const Color&);
};


#endif //ANTS_SIMULATION_VISUALIZER_H
