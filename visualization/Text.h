#ifndef ANTS_SIMULATION_TEXT_H
#define ANTS_SIMULATION_TEXT_H

#include <SDL.h>
#include <string>

#include "../Settings.h"

// Built-in pixel font, so that no font library is needed. Only English letters, digits and punctuation.
// x, y is the top left corner
void drawText(SDL_Renderer* renderer, const std::string& text, int x, int y, const Color& color);
int getTextWidth(const std::string&);
int getTextHeight();


#endif //ANTS_SIMULATION_TEXT_H
