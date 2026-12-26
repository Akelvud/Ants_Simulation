#include "StartMenu.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <limits>
#include <sstream>

#include "../visualization/Text.h"

namespace {
    // A setting that can be changed in the menu. One of the fields is NULL.
    struct Option {
        const char* name;
        int Settings::* intField;
        double Settings::* doubleField;
        double min;
        double max;
        double step;
        bool percent; // a share shown as a percentage
    };

    // To add a setting to the menu, add a line here. Default values come from Settings.h.
    const Option OPTIONS[] = {
        {"Map width",    &Settings::width,           NULL, 300, 1800, 100, false},
        {"Map height",   &Settings::height,          NULL, 300, 1000, 100, false},
        {"Ants",         &Settings::antCount,        NULL, 10, 1000, 10, false},
        {"Food sources", &Settings::foodSourceCount, NULL,  0,   30,  1, false},
        {"Food size",    &Settings::foodRadius,      NULL,  2,   40,  2, false},
        {"Walls",        &Settings::wallCount,       NULL,  0,   30,  1, false},
        {"Sight radius", &Settings::sightRadius,     NULL,  5,   60,  5, false},
        {"Wander angle", NULL, &Settings::wanderAngle,              0,     90,    5,     false},
        {"Trail fading", NULL, &Settings::foodPheromoneEvaporation, 0.001, 0.03,  0.001, true},
    };
    const int OPTION_COUNT = sizeof(OPTIONS) / sizeof(OPTIONS[0]);
    // Rows after the options
    const int SEED_ROW = OPTION_COUNT;
    const int START_ROW = SEED_ROW + 1;

    // Layout, in pixels
    const int WINDOW_WIDTH = 560;
    const int ROW_HEIGHT = 36;
    const int FIRST_ROW_Y = 30;
    const int WINDOW_HEIGHT = FIRST_ROW_Y + (START_ROW + 3) * ROW_HEIGHT;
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

    int rowY(int row) {
        // The start button is separated from the options by an empty row
        return FIRST_ROW_Y + (row == START_ROW ? row + 1 : row) * ROW_HEIGHT;
    }

    // -1 if there is no row at this height
    int findRow(int y) {
        for (int row = 0; row <= START_ROW; row++) {
            if (y >= rowY(row) && y < rowY(row) + ROW_HEIGHT) return row;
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

    window_ = SDL_CreateWindow("Ants Simulation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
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
        int row = findRow(e.motion.y);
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
            selected_ = std::max(selected_ - 1, 0);
            break;
        case SDL_SCANCODE_DOWN:
            selected_ = std::min(selected_ + 1, START_ROW);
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
    int row = findRow(y);
    if (row == -1) return;

    selected_ = row;
    if (row == START_ROW) {
        state_ = State::STARTED;
    } else if (x >= LESS_X - ROW_HEIGHT / 2 && x < MORE_X + ROW_HEIGHT / 2) {
        changeSelected(x < VALUE_X ? -1 : 1);
    }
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
        drawRow(row, OPTIONS[row].name, toText(*settings_, OPTIONS[row]));
    }
    drawRow(SEED_ROW, "Seed (type or paste)", seedToText(settings_->seed));

    const int textOffset = (ROW_HEIGHT - getTextHeight()) / 2;
    const Color& startColor = selected_ == START_ROW ? settings_->pheromoneColor : settings_->foodColor;
    drawCentered("Start", WINDOW_WIDTH / 2, rowY(START_ROW) + textOffset, startColor);
    drawCentered("Arrows or mouse to change, Enter to start", WINDOW_WIDTH / 2,
                 rowY(START_ROW) + ROW_HEIGHT + textOffset, settings_->wallColor);

    SDL_RenderPresent(renderer_);
}

void StartMenu::drawRow(int row, const std::string& name, const std::string& value) {
    const Color& color = row == selected_ ? settings_->pheromoneColor : settings_->antColor;
    int y = rowY(row) + (ROW_HEIGHT - getTextHeight()) / 2;
    drawText(renderer_, name, NAME_X, y, color);
    drawCentered("<", LESS_X, y, color);
    drawCentered(value, VALUE_X, y, color);
    drawCentered(">", MORE_X, y, color);
}

void StartMenu::drawCentered(const std::string& text, int centerX, int y, const Color& color) {
    drawText(renderer_, text, centerX - getTextWidth(text) / 2, y, color);
}
