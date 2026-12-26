#include "Visualizer.h"

#include <algorithm>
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

    // Same format as the map texture, ARGB8888
    Uint32 toPixel(const SDL_Color& color) {
        return Uint32(color.a) << 24 | Uint32(color.r) << 16 | Uint32(color.g) << 8 | Uint32(color.b);
    }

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

Visualizer::Visualizer(int width, int height) : width_(width), height_(height), pixels_(width * height) {}

Visualizer::~Visualizer() {
    if (mapTexture_ != NULL) SDL_DestroyTexture(mapTexture_);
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

    mapTexture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width_, height_);
    if (mapTexture_ == NULL) return false;

    antTexture_ = createAntTexture(renderer_, ANT_COLOR, ANT_LIMB_COLOR, BACKGROUND_COLOR);
    return antTexture_ != NULL;
}

void Visualizer::draw(const Simulation& simulation) {
    const Map& map = simulation.getMap();

    // Later layers cover earlier ones. The map fills the whole window, so there is no need to clear it
    drawMap(map);
    drawAnts(simulation.getAnts());
    drawHome(map);

    SDL_RenderPresent(renderer_);
}

void Visualizer::setTitle(const std::string& title) {
    SDL_SetWindowTitle(window_, title.c_str());
}

// Pheromone, food and walls are collected in memory and sent to SDL as one picture
void Visualizer::drawMap(const Map& map) {
    std::fill(pixels_.begin(), pixels_.end(), toPixel(BACKGROUND_COLOR));

    for (const Position& position : map.getPheromoneCells(PheromoneType::FOOD)) {
        double pheromone = map.getPheromone(PheromoneType::FOOD, position.x, position.y);
        setPixel(position, toPixel(pheromoneColor(pheromone)));
    }
    for (const Position& position : map.getFoodCells()) {
        setPixel(position, toPixel(FOOD_COLOR));
    }
    for (const Position& position : map.getWallCells()) {
        setPixel(position, toPixel(WALL_COLOR));
    }

    SDL_UpdateTexture(mapTexture_, NULL, pixels_.data(), width_ * sizeof(Uint32));
    SDL_RenderCopy(renderer_, mapTexture_, NULL, NULL);
}

void Visualizer::setPixel(const Position& position, Uint32 color) {
    pixels_[position.y * width_ + position.x] = color;
}

void Visualizer::drawAnts(const std::vector<Ant>& ants) {
    for (const Ant& ant : ants) {
        // Fractional coordinates, otherwise ants would jump from pixel to pixel
        SDL_FRect place = {
            float(ant.getExactX() - ANT_LENGTH / 2.),
            float(ant.getExactY() - ANT_WIDTH / 2.),
            float(ANT_LENGTH),
            float(ANT_WIDTH)
        };
        SDL_RenderCopyExF(renderer_, antTexture_, NULL, &place, ant.getSmoothDirection(), NULL, SDL_FLIP_NONE);
    }
}

void Visualizer::drawHome(const Map& map) {
    SDL_SetRenderDrawColor(renderer_, HOME_COLOR.r, HOME_COLOR.g, HOME_COLOR.b, HOME_COLOR.a);
    for (const Position& position : map.getHomeCells()) {
        drawSquare(position.x, position.y, HOME_CELL_SIZE);
    }
}

void Visualizer::drawSquare(int centerX, int centerY, int size) {
    SDL_Rect square = {centerX - size / 2, centerY - size / 2, size, size};
    SDL_RenderFillRect(renderer_, &square);
}
