#ifndef ANTS_SIMULATION_APPLICATION_H
#define ANTS_SIMULATION_APPLICATION_H

#include <memory>

#include "SimulationClock.h"
#include "../Settings.h"
#include "../simulation/Simulation.h"
#include "../visualization/Visualizer.h"

// Controller: handles input and connects the simulation with its view
class Application {
public:
    enum class Result { CLOSED, BACK_TO_MENU, FAILED };

    explicit Application(const Settings&);

    Result run();
private:
    const Settings settings_; // first, everything below keeps a pointer to it
    std::unique_ptr<Simulation> simulation_; // replaced on restart
    Visualizer visualizer_;
    SimulationClock clock_;
    bool running_ = false;
    Result result_ = Result::CLOSED;

    // Real speed, lower than the chosen one if the computer is too slow
    double realSpeed_ = -1; // -1 until measured
    int measuredTicks_ = 0;
    double measuredTime_ = 0; // seconds

    void startSimulation(); // from the beginning, the same seed gives the same map and ants
    void stop(Result);
    void handleEvents();
    void handleKey(SDL_Scancode);
    void paint(const Position& from, const Position& to, Uint32 buttons);
    void updateSimulation(double elapsed);
    void measureSpeed(double elapsed);
    void restartMeasuring();
    void updateTitle();
};


#endif //ANTS_SIMULATION_APPLICATION_H
