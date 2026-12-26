#include "Visualizer.h"

namespace {
    const SDL_Color BACKGROUND_COLOR = {255, 255, 255, 255};
    const SDL_Color ANT_COLOR = {0, 0, 0, 255};
    const SDL_Color FOOD_COLOR = {0, 255, 0, 255};
    const SDL_Color HOME_COLOR = {0, 0, 255, 255};

    SDL_Color pheromoneColor(double pheromone) {
        Uint8 fade = Uint8(255 - int(255.0 * pheromone / MAX_PHEROMONE));
        return {255, fade, fade, 255};
    }
}

Visualizer::Visualizer(int width, int height) : width_(width), height_(height) {}

Visualizer::~Visualizer() {
    if (renderer_ != NULL) SDL_DestroyRenderer(renderer_);
    if (window_ != NULL) SDL_DestroyWindow(window_);
    SDL_Quit();
}

bool Visualizer::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return false;

    window_ = SDL_CreateWindow("Ants Simulation", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width_, height_, SDL_WINDOW_SHOWN);
    if (window_ == NULL) return false;

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    return renderer_ != NULL;
}

void Visualizer::draw(const Simulation& simulation) {
    const Map& map = simulation.getMap();

    setColor(BACKGROUND_COLOR);
    SDL_RenderClear(renderer_);

    // Later layers cover earlier ones
    drawPheromone(map);
    drawAnts(simulation.getAnts());
    drawCells(map.getFoodCells(), FOOD_COLOR);
    drawCells(map.getHomeCells(), HOME_COLOR);

    SDL_RenderPresent(renderer_);
}

void Visualizer::setTitle(const std::string& title) {
    SDL_SetWindowTitle(window_, title.c_str());
}

void Visualizer::drawPheromone(const Map& map) {
    for (const Position& position : map.getPheromoneCells()) {
        setColor(pheromoneColor(map.getPheromone(position.x, position.y)));
        SDL_RenderDrawPoint(renderer_, position.x, position.y);
    }
}

void Visualizer::drawAnts(const std::vector<Ant>& ants) {
    setColor(ANT_COLOR);
    for (const Ant& ant : ants) {
        SDL_RenderDrawPoint(renderer_, ant.getX(), ant.getY());
    }
}

void Visualizer::drawCells(const std::set<Position>& cells, const SDL_Color& color) {
    setColor(color);
    for (const Position& position : cells) {
        SDL_RenderDrawPoint(renderer_, position.x, position.y);
    }
}

void Visualizer::setColor(const SDL_Color& color) {
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
}
