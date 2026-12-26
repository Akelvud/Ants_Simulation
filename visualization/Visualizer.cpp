#include "Visualizer.h"

#include <cmath>

#include "AntTexture.h"

namespace {
    const SDL_Color BACKGROUND_COLOR = {30, 33, 38, 255};
    const SDL_Color ANT_COLOR = {245, 245, 245, 255};
    const SDL_Color ANT_LIMB_COLOR = {155, 156, 158, 255};
    const SDL_Color FOOD_COLOR = {163, 217, 119, 255};
    const SDL_Color HOME_COLOR = {77, 163, 255, 255};
    const SDL_Color WALL_COLOR = {90, 97, 108, 255};
    const SDL_Color PHEROMONE_COLOR = {255, 138, 61, 255};

    // Drawn larger than on the map to be visible, in pixels, odd to stay centered
    const int HOME_CELL_SIZE = 7;

    // share: 0 is from, 1 is to
    SDL_Color mix(const SDL_Color& from, const SDL_Color& to, double share) {
        return {
            Uint8(from.r + (to.r - from.r) * share),
            Uint8(from.g + (to.g - from.g) * share),
            Uint8(from.b + (to.b - from.b) * share),
            255
        };
    }

    SDL_Color pheromoneColor(double pheromone) {
        // The square root makes weak trails easier to see
        return mix(BACKGROUND_COLOR, PHEROMONE_COLOR, std::sqrt(pheromone / MAX_PHEROMONE));
    }
}

Visualizer::Visualizer(int width, int height) : width_(width), height_(height) {}

Visualizer::~Visualizer() {
    if (antTexture_ != NULL) SDL_DestroyTexture(antTexture_);
    if (renderer_ != NULL) SDL_DestroyRenderer(renderer_);
    if (window_ != NULL) SDL_DestroyWindow(window_);
    SDL_Quit();
}

bool Visualizer::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return false;

    window_ = SDL_CreateWindow("Ants Simulation", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width_, height_, SDL_WINDOW_SHOWN);
    if (window_ == NULL) return false;

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer_ == NULL) return false;

    antTexture_ = createAntTexture(renderer_, ANT_COLOR, ANT_LIMB_COLOR, BACKGROUND_COLOR);
    return antTexture_ != NULL;
}

void Visualizer::draw(const Simulation& simulation) {
    const Map& map = simulation.getMap();

    setColor(BACKGROUND_COLOR);
    SDL_RenderClear(renderer_);

    // Later layers cover earlier ones
    drawPheromone(map);
    drawFood(map);
    drawAnts(simulation.getAnts());
    drawWalls(map);
    drawHome(map);

    SDL_RenderPresent(renderer_);
}

void Visualizer::setTitle(const std::string& title) {
    SDL_SetWindowTitle(window_, title.c_str());
}

void Visualizer::drawPheromone(const Map& map) {
    for (const Position& position : map.getPheromoneCells(PheromoneType::FOOD)) {
        setColor(pheromoneColor(map.getPheromone(PheromoneType::FOOD, position.x, position.y)));
        SDL_RenderDrawPoint(renderer_, position.x, position.y);
    }
}

void Visualizer::drawAnts(const std::vector<Ant>& ants) {
    for (const Ant& ant : ants) {
        SDL_Rect place = {ant.getX() - ANT_LENGTH / 2, ant.getY() - ANT_WIDTH / 2, ANT_LENGTH, ANT_WIDTH};
        SDL_RenderCopyEx(renderer_, antTexture_, NULL, &place, ant.getDirection(), NULL, SDL_FLIP_NONE);
    }
}

void Visualizer::drawFood(const Map& map) {
    setColor(FOOD_COLOR);
    for (const Position& position : map.getFoodCells()) {
        SDL_RenderDrawPoint(renderer_, position.x, position.y);
    }
}

void Visualizer::drawWalls(const Map& map) {
    setColor(WALL_COLOR);
    for (const Position& position : map.getWallCells()) {
        SDL_RenderDrawPoint(renderer_, position.x, position.y);
    }
}

void Visualizer::drawHome(const Map& map) {
    setColor(HOME_COLOR);
    for (const Position& position : map.getHomeCells()) {
        drawSquare(position.x, position.y, HOME_CELL_SIZE);
    }
}

void Visualizer::drawSquare(int centerX, int centerY, int size) {
    SDL_Rect square = {centerX - size / 2, centerY - size / 2, size, size};
    SDL_RenderFillRect(renderer_, &square);
}

void Visualizer::setColor(const SDL_Color& color) {
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
}
