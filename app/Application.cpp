#include "Application.h"

#include <iomanip>
#include <sstream>

namespace {
    // If the computer is too slow for the chosen speed, the simulation slows down but the window stays responsive
    const double MAX_UPDATE_TIME = 0.03; // seconds per frame

    const double SPEED_MEASURE_TIME = 1.; // seconds, the real speed in the title is updated this often

    double secondsSince(Uint64 start) {
        return double(SDL_GetPerformanceCounter() - start) / SDL_GetPerformanceFrequency();
    }
}

Application::Application(const SimulationConfig& config)
    : simulation_(config), visualizer_(config.width, config.height) {}

int Application::run() {
    if (!visualizer_.init()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Ants Simulation", SDL_GetError(), NULL);
        return 1;
    }
    updateTitle();

    running_ = true;
    Uint64 frameStart = SDL_GetPerformanceCounter();
    while (running_) {
        double elapsed = secondsSince(frameStart);
        frameStart = SDL_GetPerformanceCounter();

        measureSpeed(elapsed); // the ticks of the previous frame took this time
        handleEvents();
        updateSimulation(elapsed);
        visualizer_.draw(simulation_);
        SDL_Delay(1); // keeps the CPU free if VSync is not available
    }
    return 0;
}

void Application::handleEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            running_ = false;
        } else if (e.type == SDL_KEYDOWN && !e.key.repeat) {
            handleKey(e.key.keysym.scancode);
        } else if (e.type == SDL_MOUSEBUTTONDOWN) {
            Position point = {e.button.x, e.button.y};
            paint(point, point, SDL_BUTTON(e.button.button));
        } else if (e.type == SDL_MOUSEMOTION) {
            // The whole segment since the last event, so fast strokes have no gaps
            Position from = {e.motion.x - e.motion.xrel, e.motion.y - e.motion.yrel};
            paint(from, {e.motion.x, e.motion.y}, e.motion.state);
        }
    }
}

// Scancodes are physical keys, so the controls work in any keyboard layout
void Application::handleKey(SDL_Scancode key) {
    switch (key) {
        case SDL_SCANCODE_SPACE:
            clock_.togglePause();
            break;
        case SDL_SCANCODE_EQUALS:
        case SDL_SCANCODE_KP_PLUS:
            clock_.speedUp();
            break;
        case SDL_SCANCODE_MINUS:
        case SDL_SCANCODE_KP_MINUS:
            clock_.slowDown();
            break;
        default:
            return;
    }
    restartMeasuring();
    updateTitle();
}

// Left button draws food, right button draws walls, Shift turns both into an eraser
void Application::paint(const Position& from, const Position& to, Uint32 buttons) {
    if (!(buttons & (SDL_BUTTON_LMASK | SDL_BUTTON_RMASK))) return;

    CellType type = buttons & SDL_BUTTON_LMASK ? CellType::FOOD : CellType::WALL;
    if (SDL_GetModState() & KMOD_SHIFT) type = CellType::EMPTY;
    simulation_.paint(from, to, type);
}

void Application::updateSimulation(double elapsed) {
    Uint64 start = SDL_GetPerformanceCounter();
    for (int ticks = clock_.advance(elapsed); ticks > 0; ticks--) {
        simulation_.update();
        measuredTicks_++;
        if (secondsSince(start) > MAX_UPDATE_TIME) break;
    }
}

void Application::measureSpeed(double elapsed) {
    if (clock_.isPaused()) return;

    measuredTime_ += elapsed;
    if (measuredTime_ < SPEED_MEASURE_TIME) return;

    double speed = SimulationClock::toSpeed(measuredTicks_, measuredTime_);
    restartMeasuring();
    realSpeed_ = speed;
    updateTitle();
}

void Application::restartMeasuring() {
    realSpeed_ = -1;
    measuredTicks_ = 0;
    measuredTime_ = 0;
}

void Application::updateTitle() {
    std::ostringstream title;
    title << "Ants Simulation - x" << clock_.getSpeed();
    if (clock_.isPaused()) {
        title << " (paused)";
    } else if (realSpeed_ >= 0) {
        title << " (real x" << std::fixed << std::setprecision(2) << realSpeed_ << ")";
    }
    visualizer_.setTitle(title.str());
}
