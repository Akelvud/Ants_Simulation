#ifndef ANTS_SIMULATION_APPLICATION_H
#define ANTS_SIMULATION_APPLICATION_H

#include "../simulation/Simulation.h"
#include "../visualization/Visualizer.h"

// Controller: handles input and connects the simulation with its view
class Application {
public:
    explicit Application(const SimulationConfig&);

    int Run();
private:
    Simulation simulation_;
    Visualizer visualizer_;
    bool running_ = false;

    void handleEvents();
};


#endif //ANTS_SIMULATION_APPLICATION_H
