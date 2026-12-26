#include "StartMenu.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <limits>
#include <sstream>

#include "../visualization/Text.h"

namespace {
    // In the order of MapType
    const char* const MAP_TYPE_NAMES[] = {"Walls", "Maze"};
    static_assert(sizeof(MAP_TYPE_NAMES) / sizeof(MAP_TYPE_NAMES[0]) == MAP_TYPE_COUNT, "Every map type needs a name");

    const int ANY_MAP = -1;

    // A setting that can be changed in the menu. One of the fields is NULL.
    struct Option {
        int mapType; // the row is shown only for this map, ANY_MAP to show it always
        const char* name;
        int Settings::* intField;
        double Settings::* doubleField;
        double min;
        double max;
        double step;
        bool percent; // a share shown as a percentage
        const char* const* valueNames; // shown instead of numbers from 0, NULL for ordinary numbers
    };

    // To add a setting to the menu, add a line here. Default values come from Settings.h.
    // Settings of a map are shown only when that map is chosen, keep them right under the map type.
    const Option OPTIONS[] = {
        {ANY_MAP,          "Map type",     &Settings::mapType,         NULL, 0, MAP_TYPE_COUNT - 1, 1, false, MAP_TYPE_NAMES},
        {MAP_RANDOM_WALLS, "Wall count",   &Settings::wallCount,       NULL,  0,   30,  1, false},
        {MAP_MAZE,         "Maze corridor", &Settings::mazeCorridorWidth, NULL, 20, 100, 10, false},
        {MAP_MAZE,         "Maze loops",   NULL, &Settings::mazeLoopChance,           0,     1,     0.1,   true},
        {ANY_MAP,          "Map width",    &Settings::width,           NULL, 300, 1800, 100, false},
        {ANY_MAP,          "Map height",   &Settings::height,          NULL, 300, 1000, 100, false},
        {ANY_MAP,          "Ants",         &Settings::antCount,        NULL, 10, 1000, 10, false},
        {ANY_MAP,          "Food sources", &Settings::foodSourceCount, NULL,  0,   30,  1, false},
        {ANY_MAP,          "Food size",    &Settings::foodRadius,      NULL,  2,   40,  2, false},
        {ANY_MAP,          "Sight radius", &Settings::sightRadius,     NULL,  5,   60,  5, false},
        {ANY_MAP,          "Wander angle", NULL, &Settings::wanderAngle,              0,     90,    5,     false},
        {ANY_MAP,          "Trail fading", NULL, &Settings::foodPheromoneEvaporation, 0.001, 0.03,  0.001, true},
    };
    const int OPTION_COUNT = sizeof(OPTIONS) / sizeof(OPTIONS[0]);
    // Rows are numbered with the hidden ones, so a number always means the same row. These are after the options.
    const int SEED_ROW = OPTION_COUNT;
    const int START_ROW = SEED_ROW + 1;

    // Layout, in pixels
    const int WINDOW_WIDTH = 560;
    const int ROW_HEIGHT = 36;
    const int FIRST_ROW_Y = 30;
    const int NAME_X = 50;
    const int LESS_X = 310; // centers of the arrows and the value
    const int VALUE_X = 400;
    const int MORE_X = 490;

    double getValue(const Settings& settings, const Option& option) {
        return option.intField != NULL ? settings.*option.intField : settings.*option.doubleField;
    }

    void setValue(Settings& settings, const Option& option, double value) {
        if (option.intField != NULL) {
            settings.*option.intField = int(std::lround(value));
        } else {
            settings.*option.doubleField = value;
        }
    }

    std::string toText(const Settings& settings, const Option& option) {
        double value = getValue(settings, option);
        if (option.valueNames != NULL) return option.valueNames[std::lround(value)];

        std::ostringstream text;
        if (option.percent) {
            text << std::fixed << std::setprecision(1) << value * 100 << "%";
        } else {
            text << value;
        }
        return text.str();
    }

    std::string seedToText(unsigned int seed) {
        return seed == 0 ? "random" : std::to_string(seed);
    }

    // -1 if the key is not a digit
    int toDigit(SDL_Scancode key) {
        if (key == SDL_SCANCODE_0 || key == SDL_SCANCODE_KP_0) return 0;
        if (key >= SDL_SCANCODE_1 && key <= SDL_SCANCODE_9) return key - SDL_SCANCODE_1 + 1;
        if (key >= SDL_SCANCODE_KP_1 && key <= SDL_SCANCODE_KP_9) return key - SDL_SCANCODE_KP_1 + 1;
        return -1;
    }

    bool isShown(int row, int mapType) {
        return row >= OPTION_COUNT || OPTIONS[row].mapType == ANY_MAP || OPTIONS[row].mapType == mapType;
    }

    int rowY(int row, int mapType) {
        int line = row == START_ROW ? 1 : 0; // the start button is separated by an empty line
        for (int previous = 0; previous < row; previous++) {
            if (isShown(previous, mapType)) line++;
        }
        return FIRST_ROW_Y + line * ROW_HEIGHT;
    }

    // Enough for the map with the most settings, so that the window does not change its size
    int getWindowHeight() {
        int startY = 0;
        for (int mapType = 0; mapType < MAP_TYPE_COUNT; mapType++) {
            startY = std::max(startY, rowY(START_ROW, mapType));
        }
        return startY + 2 * ROW_HEIGHT; // the start button and the hint
    }

    // -1 if there is no row at this height
    int findRow(int y, int mapType) {
        for (int row = 0; row <= START_ROW; row++) {
            if (!isShown(row, mapType)) continue;
            int top = rowY(row, mapType);
            if (y >= top && y < top + ROW_HEIGHT) return row;
        }
        return -1;
    }
}

StartMenu::StartMenu(Settings* settings) : settings_(settings) {}

StartMenu::~StartMenu() {
    if (renderer_ != NULL) SDL_DestroyRenderer(renderer_);
    if (window_ != NULL) SDL_DestroyWindow(window_);
    SDL_Quit(); // also drops the events left from this window
}

bool StartMenu::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return false;

    window_ = SDL_CreateWindow("Ants Simulation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, getWindowHeight(), SDL_WINDOW_SHOWN);
    if (window_ == NULL) return false;

    renderer_ = SDL_CreateRenderer(window_, -1, 0);
    return renderer_ != NULL;
}

bool StartMenu::run() {
    draw();
    SDL_Event e;
    while (state_ == State::CHOOSING && SDL_WaitEvent(&e)) {
        do {
            handleEvent(e);
        } while (state_ == State::CHOOSING && SDL_PollEvent(&e));
        draw();
    }
    return state_ == State::STARTED;
}

void StartMenu::handleEvent(const SDL_Event& e) {
    if (e.type == SDL_QUIT) {
        state_ = State::CLOSED;
    } else if (e.type == SDL_KEYDOWN) {
        handleKey(e.key.keysym.scancode); // repeats too, so that a value can be changed by holding the key
    } else if (e.type == SDL_MOUSEMOTION) {
        int row = findRow(e.motion.y, settings_->mapType);
        if (row != -1) selected_ = row;
    } else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        handleClick(e.button.x, e.button.y);
    }
}

void StartMenu::handleKey(SDL_Scancode key) {
    // Only the seed is typed, so digits go there from any row
    int digit = toDigit(key);
    if (digit != -1) {
        selected_ = SEED_ROW;
        setSeed(Sint64(settings_->seed) * 10 + digit);
        return;
    }

    switch (key) {
        case SDL_SCANCODE_UP:
            moveSelection(-1);
            break;
        case SDL_SCANCODE_DOWN:
            moveSelection(1);
            break;
        case SDL_SCANCODE_LEFT:
            changeSelected(-1);
            break;
        case SDL_SCANCODE_RIGHT:
            changeSelected(1);
            break;
        case SDL_SCANCODE_V:
            if (SDL_GetModState() & KMOD_CTRL) pasteSeed();
            break;
        case SDL_SCANCODE_BACKSPACE:
            selected_ = SEED_ROW;
            setSeed(settings_->seed / 10);
            break;
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:
            state_ = State::STARTED;
            break;
        default:
            break;
    }
}

// The left half of the value makes it smaller, the right half makes it larger
void StartMenu::handleClick(int x, int y) {
    int row = findRow(y, settings_->mapType);
    if (row == -1) return;

    selected_ = row;
    if (row == START_ROW) {
        state_ = State::STARTED;
    } else if (x >= LESS_X - ROW_HEIGHT / 2 && x < MORE_X + ROW_HEIGHT / 2) {
        changeSelected(x < VALUE_X ? -1 : 1);
    }
}

void StartMenu::moveSelection(int direction) {
    int row = selected_ + direction;
    while (row >= 0 && row <= START_ROW && !isShown(row, settings_->mapType)) row += direction;
    if (row >= 0 && row <= START_ROW) selected_ = row;
}

void StartMenu::changeSelected(int direction) {
    if (selected_ == START_ROW) return;
    if (selected_ == SEED_ROW) {
        setSeed(Sint64(settings_->seed) + direction);
        return;
    }

    const Option& option = OPTIONS[selected_];
    // Whole steps, otherwise rounding errors would add up
    double steps = std::round(getValue(*settings_, option) / option.step) + direction;
    setValue(*settings_, option, std::min(std::max(steps * option.step, option.min), option.max));
}

void StartMenu::setSeed(Sint64 seed) {
    if (seed < 0 || seed > std::numeric_limits<unsigned int>::max()) return;
    settings_->seed = (unsigned int)seed;
}

// Takes the first number in the clipboard, so spaces and words around it do not matter
void StartMenu::pasteSeed() {
    char* clipboard = SDL_GetClipboardText();
    std::string text = clipboard != NULL ? clipboard : "";
    SDL_free(clipboard);

    size_t start = text.find_first_of("0123456789");
    if (start == std::string::npos) return;

    selected_ = SEED_ROW;
    setSeed(std::strtoll(text.c_str() + start, NULL, 10));
}

void StartMenu::draw() {
    const Color& background = settings_->backgroundColor;
    SDL_SetRenderDrawColor(renderer_, background.r, background.g, background.b, 255);
    SDL_RenderClear(renderer_);

    for (int row = 0; row < OPTION_COUNT; row++) {
        if (!isShown(row, settings_->mapType)) continue;
        drawRow(row, OPTIONS[row].name, toText(*settings_, OPTIONS[row]));
    }
    drawRow(SEED_ROW, "Seed (type or paste)", seedToText(settings_->seed));

    const int textOffset = (ROW_HEIGHT - getTextHeight()) / 2;
    const Color& startColor = selected_ == START_ROW ? settings_->pheromoneColor : settings_->foodColor;
    const int startY = rowY(START_ROW, settings_->mapType);
    drawCentered("Start", WINDOW_WIDTH / 2, startY + textOffset, startColor);
    drawCentered("Arrows or mouse to change, Enter to start", WINDOW_WIDTH / 2,
                 startY + ROW_HEIGHT + textOffset, settings_->wallColor);

    SDL_RenderPresent(renderer_);
}

void StartMenu::drawRow(int row, const std::string& name, const std::string& value) {
    const Color& color = row == selected_ ? settings_->pheromoneColor : settings_->antColor;
    int y = rowY(row, settings_->mapType) + (ROW_HEIGHT - getTextHeight()) / 2;
    drawText(renderer_, name, NAME_X, y, color);
    drawCentered("<", LESS_X, y, color);
    drawCentered(value, VALUE_X, y, color);
    drawCentered(">", MORE_X, y, color);
}

void StartMenu::drawCentered(const std::string& text, int centerX, int y, const Color& color) {
    drawText(renderer_, text, centerX - getTextWidth(text) / 2, y, color);
}
