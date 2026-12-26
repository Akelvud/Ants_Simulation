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
    Settings settings;
    // The seed from the window title can be passed as an argument to repeat that run
    if (argc > 1) settings.seed = (unsigned int)strtoul(argv[1], NULL, 10);
    if (!chooseSettings(&settings)) return 0;

    if (settings.seed == 0) settings.seed = (unsigned int)time(NULL);
    srand(settings.seed);
    Application app{settings};
    return app.run();
}
