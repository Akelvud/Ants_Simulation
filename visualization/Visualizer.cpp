#include "Visualizer.h"

namespace {
    const Color BACKGROUND_COLOR(255, 255, 255);
    const Color ANT_COLOR(0, 0, 0);
    const Color FOOD_COLOR(0, 255, 0);
    const Color HOME_COLOR(0, 0, 255);

    Color pheromoneColor(double pheromone) {
        int fade = 255 - int(255.0 * pheromone / MAX_PHEROMONE);
        return Color(255, fade, fade);
    }
}

Visualizer::Visualizer(int width, int height) : width_(width), height_(height) {}

Visualizer::~Visualizer() {
    if (ren_ != NULL) SDL_DestroyRenderer(ren_);
    if (win_ != NULL) SDL_DestroyWindow(win_);
    SDL_Quit();
}

bool Visualizer::Init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return false;

    win_ = SDL_CreateWindow("Ants Simulation", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width_, height_, SDL_WINDOW_SHOWN);
    if (win_ == NULL) return false;

    ren_ = SDL_CreateRenderer(win_, -1, SDL_RENDERER_ACCELERATED);
    return ren_ != NULL;
}

void Visualizer::Draw(const Simulation& simulation) {
    const Map& map = simulation.GetMap();

    setColor(BACKGROUND_COLOR);
    SDL_RenderClear(ren_);

    // Later layers cover earlier ones
    drawPheromone(map);
    drawAnts(simulation.GetAnts());
    drawCells(map.getFoodCells(), FOOD_COLOR);
    drawCells(map.getHomeCells(), HOME_COLOR);

    SDL_RenderPresent(ren_);
}

void Visualizer::drawPheromone(const Map& map) {
    for (const Cell& cell : map.getPheromoneCells()) {
        setColor(pheromoneColor(map.getPheromone(cell.first, cell.second)));
        SDL_RenderDrawPoint(ren_, cell.first, cell.second);
    }
}

void Visualizer::drawAnts(const std::vector<Ant>& ants) {
    setColor(ANT_COLOR);
    for (const Ant& ant : ants) {
        SDL_RenderDrawPoint(ren_, ant.GetX(), ant.GetY());
    }
}

void Visualizer::drawCells(const std::set<Cell>& cells, const Color& color) {
    setColor(color);
    for (const Cell& cell : cells) {
        SDL_RenderDrawPoint(ren_, cell.first, cell.second);
    }
}

void Visualizer::setColor(const Color& color) {
    SDL_SetRenderDrawColor(ren_, color.GetR(), color.GetG(), color.GetB(), 0xFF);
}
