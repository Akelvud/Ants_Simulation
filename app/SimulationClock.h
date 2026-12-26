#ifndef ANTS_SIMULATION_SIMULATIONCLOCK_H
#define ANTS_SIMULATION_SIMULATIONCLOCK_H

// Converts real time into simulation ticks, so the speed does not depend on FPS
class SimulationClock {
public:
    void togglePause();
    void speedUp();
    void slowDown();

    bool isPaused() const;
    double getSpeed() const;

    // Takes seconds passed since the last call, returns how many ticks to run now
    int advance(double);

    // Speed at which this many ticks take this many seconds
    static double toSpeed(int ticks, double seconds);
private:
    bool paused_ = false;
    int speedIndex_ = 2; // x1
    double pendingTicks_ = 0;
};


#endif //ANTS_SIMULATION_SIMULATIONCLOCK_H
