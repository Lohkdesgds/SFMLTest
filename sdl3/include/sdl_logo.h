#pragma once

#include "logo.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <battery/embed.hpp>
#include <math.h>
#include <memory>

class SDLLogo : public Logo {
    SDL_Texture* ref;
    SDL_Renderer* renderer;
    const unsigned int w, h;

    unsigned int get_w() const;
    unsigned int get_h() const;
public:
    SDLLogo(SDL_Renderer* renderer, SDL_Texture* ref, int tw, int th);

    void update_draw(const double fps) override;
};