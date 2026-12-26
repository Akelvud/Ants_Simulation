#include "SimulationClock.h"

#include <algorithm>

namespace {
    const double TICKS_PER_SECOND = 60.;
    const double MAX_FRAME_TIME = 0.1; // seconds, prevents a jump after the window was frozen or dragged

    const double SPEEDS[] = {0.25, 0.5, 1., 2., 4., 8., 16., 32.};
    const int SPEED_COUNT = sizeof(SPEEDS) / sizeof(SPEEDS[0]);
}

void SimulationClock::togglePause() {
    paused_ = !paused_;
}

void SimulationClock::speedUp() {
    speedIndex_ = std::min(speedIndex_ + 1, SPEED_COUNT - 1);
}

void SimulationClock::slowDown() {
    speedIndex_ = std::max(speedIndex_ - 1, 0);
}

bool SimulationClock::isPaused() const {
    return paused_;
}

double SimulationClock::getSpeed() const {
    return SPEEDS[speedIndex_];
}

int SimulationClock::advance(double seconds) {
    if (paused_) return 0;

    pendingTicks_ += std::min(seconds, MAX_FRAME_TIME) * TICKS_PER_SECOND * getSpeed();
    int ticks = int(pendingTicks_);
    pendingTicks_ -= ticks;
    return ticks;
}

double SimulationClock::toSpeed(int ticks, double seconds) {
    return ticks / (seconds * TICKS_PER_SECOND);
}
