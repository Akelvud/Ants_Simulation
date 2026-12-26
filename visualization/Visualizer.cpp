#include "Visualizer.h"

int Visualizer::SCREEN_WIDTH_ = 0;
int Visualizer::SCREEN_HEIGHT_ = 0;

SDL_Window *Visualizer::win_ = NULL;
SDL_Renderer *Visualizer::ren_ = NULL;
SDL_Texture *Visualizer::canvas_ = NULL;

vector<vector<Color> > Visualizer::lastColorMap_ = vector<vector<Color> > (0);

bool Visualizer::Init(int width, int height) {
    SCREEN_HEIGHT_ = height;
    SCREEN_WIDTH_ = width;

    lastColorMap_ = vector<vector<Color> > (width, (vector<Color>(height)));

    bool ok = true;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        cout << "Can't init SDL: " << SDL_GetError() << endl;
    }

    win_ = SDL_CreateWindow("Ants Simulation", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH_, SCREEN_HEIGHT_, SDL_WINDOW_SHOWN);
    if (win_ == NULL) {
        cout << "Can't create window: " << SDL_GetError() << endl;
        ok = false;
    }

    ren_ = SDL_CreateRenderer(win_, -1, SDL_RENDERER_ACCELERATED);
    if (ren_ == NULL) {
        cout << "Can't create renderer: " << SDL_GetError() << endl;
        ok = false;
    }

    canvas_ = SDL_CreateTexture(ren_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH_, SCREEN_HEIGHT_);
    if (canvas_ == NULL) {
        cout << "Can't create canvas: " << SDL_GetError() << endl;
        ok = false;
    }
    SDL_SetRenderTarget(ren_, canvas_);

    SDL_SetRenderDrawColor(ren_, 0xFF, 0xFF, 0xFF, 0x00);
    SDL_RenderClear(ren_);

    SDL_SetRenderDrawColor(ren_, 0, 0, 0, 0x00);

    return ok;
}

void Visualizer::Quit() {
    SDL_DestroyTexture(canvas_);
    canvas_ = NULL;

    SDL_DestroyWindow(win_);
    win_ = NULL;

    SDL_DestroyRenderer(ren_);
    ren_ = NULL;

    SDL_Quit();
}

void Visualizer::Render(vector<vector<Color>>& ColorMap) {
    for (int i = 0; i < SCREEN_WIDTH_; i++) {
        for (int j = 0; j <  SCREEN_HEIGHT_; j++) {
            if (lastColorMap_[i][j] != ColorMap[i][j]) {
                lastColorMap_[i][j] = ColorMap[i][j];

                PixelDraw(i, j, lastColorMap_[i][j]);
            }
        }
    }

    RenderPresent();
}

void Visualizer::PixelDraw(int x, int y, const Color& color) {
    SDL_SetRenderDrawColor(ren_, color.GetR(), color.GetG(), color.GetB(), 0x00);
    SDL_RenderDrawPoint(ren_, x, y);
}

void Visualizer::RenderPresent() {
    SDL_SetRenderTarget(ren_, NULL);
    SDL_RenderCopy(ren_, canvas_, NULL, NULL);
    SDL_RenderPresent(ren_);
    SDL_SetRenderTarget(ren_, canvas_);
}
