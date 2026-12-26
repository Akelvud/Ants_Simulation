#ifndef ANTS_SIMULATION_ANTTEXTURE_H
#define ANTS_SIMULATION_ANTTEXTURE_H

#include <SDL.h>

// Size of an ant on the screen, in pixels
const int ANT_LENGTH = 8;
const int ANT_WIDTH = 6;

// Draws an ant facing right, returns NULL on error.
// The outline separates ants that overlap each other.
SDL_Texture* createAntTexture(SDL_Renderer*, const SDL_Color& body, const SDL_Color& limbs, const SDL_Color& outline);


#endif //ANTS_SIMULATION_ANTTEXTURE_H
