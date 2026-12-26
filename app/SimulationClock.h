#ifndef ANTS_SIMULATION_SIMULATIONCLOCK_H
#define ANTS_SIMULATION_SIMULATIONCLOCK_H

#include "../Settings.h"

// Converts real time into simulation ticks, so the speed does not depend on FPS
class SimulationClock {
public:
    explicit SimulationClock(const Settings*); // the settings have to outlive the clock

    void togglePause();
    void speedUp();
    void slowDown();

    bool isPaused() const;
    double getSpeed() const;

    // Takes seconds passed since the last call, returns how many ticks to run now
    int advance(double seconds);

    // Speed at which this many ticks take this many seconds
    double toSpeed(int ticks, double seconds) const;
private:
    const Settings* settings_;
    bool paused_ = false;
    double speed_;
    double pendingTicks_ = 0;
};


#endif //ANTS_SIMULATION_SIMULATIONCLOCK_H
