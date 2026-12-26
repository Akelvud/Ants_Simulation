#ifndef ANTS_SIMULATION_APPLICATION_H
#define ANTS_SIMULATION_APPLICATION_H

#include "SimulationClock.h"
#include "../simulation/Simulation.h"
#include "../visualization/Visualizer.h"

// Controller: handles input and connects the simulation with its view
class Application {
public:
    explicit Application(const SimulationConfig&);

    int run();
private:
    Simulation simulation_;
    Visualizer visualizer_;
    SimulationClock clock_;
    bool running_ = false;

    void handleEvents();
    void handleKey(SDL_Scancode);
    void paint(const Position&, const Position&, Uint32);
    void updateSimulation(double);
    void updateTitle();
};


#endif //ANTS_SIMULATION_APPLICATION_H
