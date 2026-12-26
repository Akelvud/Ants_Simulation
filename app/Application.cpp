#include "Application.h"

Application::Application(const SimulationConfig& config)
    : simulation_(config), visualizer_(config.width, config.height) {}

int Application::Run() {
    if (!visualizer_.Init()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Ants Simulation", SDL_GetError(), NULL);
        return 1;
    }

    running_ = true;
    while (running_) {
        handleEvents();
        simulation_.Update();
        visualizer_.Draw(simulation_);
    }
    return 0;
}

void Application::handleEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            running_ = false;
        }
    }
}
