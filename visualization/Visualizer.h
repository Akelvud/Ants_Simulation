#ifndef ANTS_SIMULATION_VISUALIZER_H
#define ANTS_SIMULATION_VISUALIZER_H

#include <SDL.h>
#include <string>
#include <vector>

#include "../Settings.h"
#include "../simulation/Simulation.h"

// View: draws the current state of the simulation and never changes it
class Visualizer {
public:
    explicit Visualizer(const Settings*); // the settings have to outlive the visualizer
    ~Visualizer();

    Visualizer(const Visualizer&) = delete;
    Visualizer& operator=(const Visualizer&) = delete;

    bool init();
    void draw(const Simulation&);
    void setTitle(const std::string&);

    void toggleFoodPheromone();
    void toggleHomePheromone();
    void toggleDrawing(); // without drawing the computer has more time for the simulation
    bool isDrawing() const;
    void restoreWindow(); // call when the system has lost the picture in the window
private:
    const Settings* settings_;
    int width_;
    int height_;

    SDL_Window* window_ = NULL;
    SDL_Renderer* renderer_ = NULL;
    SDL_Texture* mapTexture_ = NULL;
    SDL_Texture* antTexture_ = NULL;

    std::vector<Uint32> pixels_; // the map picture, row by row

    bool foodPheromoneShown_ = true;
    bool homePheromoneShown_ = false;
    bool drawing_ = true;
    bool placeholderShown_ = false; // drawn once when drawing is turned off

    void drawPlaceholder();
    void drawMap(const Map&);
    void drawPheromone(const Map&, PheromoneType, const Color&);
    void setPixel(const Position& position, Uint32 color);
    void drawAnts(const std::vector<Ant>&);
    void drawHome(const Map&);
    void drawSquare(int centerX, int centerY, int size);
};


#endif //ANTS_SIMULATION_VISUALIZER_H
