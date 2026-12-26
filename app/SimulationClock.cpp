#include "SimulationClock.h"

#include <algorithm>

SimulationClock::SimulationClock(const Settings* settings) : settings_(settings), speed_(settings->startSpeed) {}

void SimulationClock::togglePause() {
    paused_ = !paused_;
}

void SimulationClock::speedUp() {
    speed_ = std::min(speed_ * 2, settings_->maxSpeed);
}

void SimulationClock::slowDown() {
    speed_ = std::max(speed_ / 2, settings_->minSpeed);
}

bool SimulationClock::isPaused() const {
    return paused_;
}

double SimulationClock::getSpeed() const {
    return speed_;
}

int SimulationClock::advance(double seconds) {
    if (paused_) return 0;

    pendingTicks_ += std::min(seconds, settings_->maxFrameTime) * settings_->ticksPerSecond * getSpeed();
    int ticks = int(pendingTicks_);
    pendingTicks_ -= ticks;
    return ticks;
}

double SimulationClock::toSpeed(int ticks, double seconds) const {
    return ticks / (seconds * settings_->ticksPerSecond);
}
