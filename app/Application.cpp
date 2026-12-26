#include "Application.h"

#include <cassert>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <string>

namespace {
    double secondsSince(Uint64 start) {
        return double(SDL_GetPerformanceCounter() - start) / SDL_GetPerformanceFrequency();
    }

    // Stops a Debug build if settings are out of limits or contradict each other
    const Settings& checked(const Settings& settings) {
        assert(settings.sizesArePositive());
        assert(settings.homeSmellLeadsHome());
        assert(settings.pheromoneLimitsAreOrdered());
        assert(settings.wallLengthsAreOrdered());
        assert(settings.speedsAreOrdered());
        return settings;
    }
}

Application::Application(const Settings& settings)
    : settings_(checked(settings)), visualizer_(&settings_), clock_(&settings_) {
    startSimulation();
}

Application::Result Application::run() {
    if (!visualizer_.init()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Ants Simulation", SDL_GetError(), NULL);
        return Result::FAILED;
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
        visualizer_.draw(*simulation_);
        SDL_Delay(1); // keeps the CPU free if VSync is not available
    }
    return result_;
}

void Application::startSimulation() {
    srand(settings_.seed);
    simulation_ = std::make_unique<Simulation>(&settings_);
}

void Application::stop(Result result) {
    running_ = false;
    result_ = result;
}

void Application::handleEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            stop(Result::CLOSED);
        } else if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_EXPOSED) {
            visualizer_.restoreWindow();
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
        case SDL_SCANCODE_V:
            visualizer_.toggleDrawing(); // changes the real speed too
            break;
        case SDL_SCANCODE_R:
            startSimulation();
            break;
        case SDL_SCANCODE_M:
            stop(Result::BACK_TO_MENU);
            return;
        case SDL_SCANCODE_F:
            visualizer_.toggleFoodPheromone();
            return;
        case SDL_SCANCODE_H:
            visualizer_.toggleHomePheromone();
            return;
        case SDL_SCANCODE_A:
            simulation_->spawnAnts(settings_.spawnedAntCount);
            return;
        case SDL_SCANCODE_C:
            // The seed can be pasted into the start menu to repeat this run
            if (SDL_GetModState() & KMOD_CTRL) SDL_SetClipboardText(std::to_string(settings_.seed).c_str());
            return;
        default:
            return;
    }
    restartMeasuring();
    updateTitle();
}

// Left button draws food, right button draws walls, Shift turns both into an eraser
void Application::paint(const Position& from, const Position& to, Uint32 buttons) {
    if (!(buttons & (SDL_BUTTON_LMASK | SDL_BUTTON_RMASK))) return;
    if (!visualizer_.isDrawing()) return; // nobody sees what is being drawn

    CellType type = buttons & SDL_BUTTON_LMASK ? CellType::FOOD : CellType::WALL;
    if (SDL_GetModState() & KMOD_SHIFT) type = CellType::EMPTY;
    simulation_->paint(from, to, type);
}

void Application::updateSimulation(double elapsed) {
    Uint64 start = SDL_GetPerformanceCounter();
    for (int ticks = clock_.advance(elapsed); ticks > 0; ticks--) {
        simulation_->update();
        measuredTicks_++;
        if (secondsSince(start) > settings_.maxUpdateTime) break;
    }
}

void Application::measureSpeed(double elapsed) {
    if (clock_.isPaused()) return;

    measuredTime_ += elapsed;
    if (measuredTime_ < settings_.speedMeasureTime) return;

    double speed = clock_.toSpeed(measuredTicks_, measuredTime_);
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
    title << " - seed " << settings_.seed;
    visualizer_.setTitle(title.str());
}
