#ifndef ANTS_SIMULATION_VISUALIZER_H
#define ANTS_SIMULATION_VISUALIZER_H

#include <SDL.h>
#include <string>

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
    SDL_Texture* antTexture_ = NULL;

    void drawPheromone(const Map&);
    void drawAnts(const std::vector<Ant>&);
    void drawFood(const Map&);
    void drawHome(const Map&);
    void drawWalls(const Map&);
    void drawSquare(int, int, int);
    void setColor(const SDL_Color&);
};


#endif //ANTS_SIMULATION_VISUALIZER_H
