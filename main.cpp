#include <SDL.h>
#include <cstdlib>
#include <ctime>

#include "app/Application.h"

int main(int argc, char** argv) {
    srand(time(NULL));

    Application app{Settings()};
    return app.run();
}
