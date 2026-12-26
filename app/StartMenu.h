#ifndef ANTS_SIMULATION_STARTMENU_H
#define ANTS_SIMULATION_STARTMENU_H

#include <SDL.h>
#include <string>

#include "../Settings.h"

// Window shown before the simulation, changes the most interesting settings
class StartMenu {
public:
    explicit StartMenu(Settings* settings); // the settings have to outlive the menu
    ~StartMenu();

    StartMenu(const StartMenu&) = delete;
    StartMenu& operator=(const StartMenu&) = delete;

    bool init();
    bool run(); // returns false if the window was closed
private:
    enum class State { CHOOSING, STARTED, CLOSED };

    Settings* settings_;
    SDL_Window* window_ = NULL;
    SDL_Renderer* renderer_ = NULL;
    State state_ = State::CHOOSING;
    int selected_ = 0; // row: options, then the seed, then the start button

    void handleEvent(const SDL_Event&);
    void handleKey(SDL_Scancode);
    void handleClick(int x, int y);
    void moveSelection(int direction); // 1 is down, -1 is up, skips hidden rows
    void changeSelected(int direction); // 1 is more, -1 is less
    void setSeed(Sint64 seed); // ignores numbers that do not fit
    void pasteSeed();

    void draw();
    void drawRow(int row, const std::string& name, const std::string& value);
    void drawCentered(const std::string& text, int centerX, int y, const Color& color);
};


#endif //ANTS_SIMULATION_STARTMENU_H
