#include "Visualizer.h"

#include <algorithm>
#include <cmath>

#include "AntTexture.h"
#include "Text.h"

namespace {
    // Same format as the map texture, ARGB8888
    Uint32 toPixel(const Color& color) {
        return Uint32(255) << 24 | Uint32(color.r) << 16 | Uint32(color.g) << 8 | Uint32(color.b);
    }

    Color toColor(Uint32 pixel) {
        return {Uint8(pixel >> 16), Uint8(pixel >> 8), Uint8(pixel)};
    }

    // share: 0 is from, 1 is to
    Color mix(const Color& from, const Color& to, double share) {
        return {
            Uint8(from.r + (to.r - from.r) * share),
            Uint8(from.g + (to.g - from.g) * share),
            Uint8(from.b + (to.b - from.b) * share)
        };
    }
}

Visualizer::Visualizer(const Settings* settings)
    : settings_(settings), width_(settings->width), height_(settings->height), pixels_(width_ * height_) {}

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

    antTexture_ = createAntTexture(renderer_, *settings_);
    return antTexture_ != NULL;
}

void Visualizer::draw(const Simulation& simulation) {
    if (!drawing_) {
        if (!placeholderShown_) drawPlaceholder();
        return;
    }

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

void Visualizer::toggleFoodPheromone() {
    foodPheromoneShown_ = !foodPheromoneShown_;
}

void Visualizer::toggleHomePheromone() {
    homePheromoneShown_ = !homePheromoneShown_;
}

void Visualizer::toggleDrawing() {
    drawing_ = !drawing_;
    placeholderShown_ = false;
}

bool Visualizer::isDrawing() const {
    return drawing_;
}

void Visualizer::restoreWindow() {
    placeholderShown_ = false;
}

// Shown instead of the simulation, otherwise the window would look frozen
void Visualizer::drawPlaceholder() {
    const Color& background = settings_->backgroundColor;
    SDL_SetRenderDrawColor(renderer_, background.r, background.g, background.b, 255);
    SDL_RenderClear(renderer_);

    const std::string text = "Drawing is off (V)";
    drawText(renderer_, text, (width_ - getTextWidth(text)) / 2, (height_ - getTextHeight()) / 2, settings_->antColor);

    SDL_RenderPresent(renderer_);
    placeholderShown_ = true;
}

// Pheromone, food and walls are collected in memory and sent to SDL as one picture
void Visualizer::drawMap(const Map& map) {
    std::fill(pixels_.begin(), pixels_.end(), toPixel(settings_->backgroundColor));

    if (homePheromoneShown_) drawPheromone(map, PheromoneType::HOME, settings_->homePheromoneColor);
    if (foodPheromoneShown_) drawPheromone(map, PheromoneType::FOOD, settings_->pheromoneColor);
    for (const Position& position : map.getFoodCells()) {
        setPixel(position, toPixel(settings_->foodColor));
    }
    for (const Position& position : map.getWallCells()) {
        setPixel(position, toPixel(settings_->wallColor));
    }

    SDL_UpdateTexture(mapTexture_, NULL, pixels_.data(), width_ * sizeof(Uint32));
    SDL_RenderCopy(renderer_, mapTexture_, NULL, NULL);
}

// Mixes with the picture below, so that both kinds of pheromone are visible in one cell
void Visualizer::drawPheromone(const Map& map, PheromoneType type, const Color& color) {
    for (const Position& position : map.getPheromoneCells(type)) {
        // The square root makes weak trails easier to see
        double share = std::sqrt(map.getPheromone(type, position.x, position.y) / settings_->maxPheromone);
        Color below = toColor(pixels_[position.y * width_ + position.x]);
        setPixel(position, toPixel(mix(below, color, share)));
    }
}

void Visualizer::setPixel(const Position& position, Uint32 color) {
    pixels_[position.y * width_ + position.x] = color;
}

void Visualizer::drawAnts(const std::vector<Ant>& ants) {
    for (const Ant& ant : ants) {
        // Fractional coordinates, otherwise ants would jump from pixel to pixel
        SDL_FRect place = {
            float(ant.getExactX() - settings_->antLength / 2.),
            float(ant.getExactY() - settings_->antWidth / 2.),
            float(settings_->antLength),
            float(settings_->antWidth)
        };
        SDL_RenderCopyExF(renderer_, antTexture_, NULL, &place, ant.getSmoothDirection(), NULL, SDL_FLIP_NONE);
    }
}

void Visualizer::drawHome(const Map& map) {
    const Color& color = settings_->homeColor;
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, 255);
    for (const Position& position : map.getHomeCells()) {
        drawSquare(position.x, position.y, settings_->homeCellSize);
    }
}

void Visualizer::drawSquare(int centerX, int centerY, int size) {
    SDL_Rect square = {centerX - size / 2, centerY - size / 2, size, size};
    SDL_RenderFillRect(renderer_, &square);
}
