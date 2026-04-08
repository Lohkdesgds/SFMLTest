#include "sdl_logo.h"

#include <math.h>


unsigned int SDLLogo::get_w() const {
    return w;
}

unsigned int SDLLogo::get_h() const {
    return h;
}

SDLLogo::SDLLogo(SDL_Renderer* renderer, SDL_Texture* ref, int tw, int th)
    : renderer(renderer), ref(ref), w(static_cast<unsigned int>(tw)), h(static_cast<unsigned int>(th))
{
}


void SDLLogo::update_draw(const double fps) {
    Logo::update_draw(fps);
    
    SDL_FRect dst_rect;
    dst_rect.x = draw_x;
    dst_rect.y = draw_y;
    dst_rect.w = (float)get_w();
    dst_rect.h = (float)get_h();
    SDL_RenderTexture(renderer, ref, NULL, &dst_rect);
}