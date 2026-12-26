#ifndef ANTS_SIMULATION_ANTTEXTURE_H
#define ANTS_SIMULATION_ANTTEXTURE_H

#include <SDL.h>

#include "../Settings.h"

// Draws an ant facing right, returns NULL on error.
// The outline separates ants that overlap each other.
SDL_Texture* createAntTexture(SDL_Renderer*, const Settings&);


#endif //ANTS_SIMULATION_ANTTEXTURE_H
