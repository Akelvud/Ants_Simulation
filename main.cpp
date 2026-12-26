#include <SDL.h>
#include <cstdlib>
#include <ctime>

#include "app/Application.h"

int main(int argc, char** argv) {
    Settings settings;
    // The seed from the window title can be passed as an argument to repeat that run
    if (argc > 1) settings.seed = (unsigned int)strtoul(argv[1], NULL, 10);
    if (settings.seed == 0) settings.seed = (unsigned int)time(NULL);
    srand(settings.seed);

    Application app{settings};
    return app.run();
}
