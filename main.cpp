#include <SDL.h>
#include <cstdlib>
#include <ctime>

#include "app/Application.h"
#include "app/StartMenu.h"

// Returns false if there is nothing to start
bool chooseSettings(Settings* settings) {
    StartMenu menu(settings);
    if (!menu.init()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Ants Simulation", SDL_GetError(), NULL);
        return false;
    }
    return menu.run();
}

int main(int argc, char** argv) {
    Settings chosen; // kept between runs, so the menu opens again with the same choice
    // The seed from the window title can be passed as an argument to repeat that run
    if (argc > 1) chosen.seed = (unsigned int)strtoul(argv[1], NULL, 10);

    while (chooseSettings(&chosen)) {
        Settings settings = chosen; // a copy, so a random seed stays random in the menu
        if (settings.seed == 0) settings.seed = (unsigned int)time(NULL);

        Application app{settings};
        Application::Result result = app.run();
        if (result == Application::Result::FAILED) return 1;
        if (result == Application::Result::CLOSED) return 0;
    }
    return 0;
}
