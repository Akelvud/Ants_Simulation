#include "AntTexture.h"

#include <algorithm>
#include <cmath>

namespace {
    // The texture is larger than the ant on the screen, so that it stays smooth when rotated
    const int TEXTURE_SCALE = 2;
    const int SAMPLES = 4; // per pixel side, for smooth edges

    // Shapes are described in a 14 x 10 area, (0, 0) is the center of the ant
    const double AREA_LENGTH = 14.;
    const double AREA_WIDTH = 10.;

    struct Ellipse { double x, y, radiusX, radiusY; };
    struct Line { double x1, y1, x2, y2; };

    const Ellipse BODY[] = {
        {-3.4, 0, 2.6, 1.7}, // abdomen
        { 0.4, 0, 1.6, 0.9}, // thorax
        { 3.3, 0, 1.5, 1.3}, // head
    };

    // One side only, the other one is mirrored
    const Line LIMBS[] = {
        {-0.4, 0.5, -3.0, 4.2}, // legs
        { 0.4, 0.5,  0.4, 4.4},
        { 1.2, 0.5,  3.2, 4.0},
        { 4.2, 0.6,  6.4, 2.2}, // antenna
    };
    const double LIMB_THICKNESS = 0.8;
    const double OUTLINE_THICKNESS = 0.8;

    bool isInside(const Ellipse& e, double border, double x, double y) {
        double dx = (x - e.x) / (e.radiusX + border);
        double dy = (y - e.y) / (e.radiusY + border);
        return dx * dx + dy * dy <= 1;
    }

    bool isInside(const Line& l, double x, double y) {
        double dx = l.x2 - l.x1;
        double dy = l.y2 - l.y1;
        double t = ((x - l.x1) * dx + (y - l.y1) * dy) / (dx * dx + dy * dy);
        t = std::min(std::max(t, 0.), 1.);
        return std::hypot(x - l.x1 - t * dx, y - l.y1 - t * dy) <= LIMB_THICKNESS / 2;
    }

    bool isBody(double border, double x, double y) {
        for (const Ellipse& part : BODY) {
            if (isInside(part, border, x, y)) return true;
        }
        return false;
    }

    bool isLimb(double x, double y) {
        for (const Line& limb : LIMBS) {
            if (isInside(limb, x, std::abs(y))) return true;
        }
        return false;
    }
}

SDL_Texture* createAntTexture(SDL_Renderer* renderer, const SDL_Color& body, const SDL_Color& limbs, const SDL_Color& outline) {
    const int width = ANT_LENGTH * TEXTURE_SCALE;
    const int height = ANT_WIDTH * TEXTURE_SCALE;

    // Average color and coverage of several samples inside the pixel
    auto pixelColor = [&](int pixelX, int pixelY) -> Uint32 {
        int hits = 0, r = 0, g = 0, b = 0;
        for (int i = 0; i < SAMPLES; i++) {
            for (int j = 0; j < SAMPLES; j++) {
                double x = ((pixelX + (i + 0.5) / SAMPLES) / width - 0.5) * AREA_LENGTH;
                double y = ((pixelY + (j + 0.5) / SAMPLES) / height - 0.5) * AREA_WIDTH;

                const SDL_Color* color = NULL;
                if (isBody(0, x, y)) color = &body;
                else if (isBody(OUTLINE_THICKNESS, x, y)) color = &outline;
                else if (isLimb(x, y)) color = &limbs;
                if (color == NULL) continue;

                hits++;
                r += color->r;
                g += color->g;
                b += color->b;
            }
        }
        if (hits == 0) return 0;

        Uint32 alpha = 255 * hits / (SAMPLES * SAMPLES);
        return alpha << 24 | Uint32(r / hits) << 16 | Uint32(g / hits) << 8 | Uint32(b / hits);
    };

    Uint32 pixels[width * height];
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            pixels[y * width + x] = pixelColor(x, y);
        }
    }

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, width, height);
    if (texture == NULL) return NULL;

    SDL_UpdateTexture(texture, NULL, pixels, width * sizeof(Uint32));
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(texture, SDL_ScaleModeLinear);
    return texture;
}
