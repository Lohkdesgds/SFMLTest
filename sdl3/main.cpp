#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <battery/embed.hpp>
#include <math.h>
#include <chrono>
#include <iostream>

#include "async_update.h"
#include "fps_counter.h"

#include "sdl_logo.h"

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;
// check font https://github.com/odinphillips/HelloWorld_SDL3_ttf/blob/main/CMakeLists.txt
static int texture_width = 0;
static int texture_height = 0;
static FPSCounter fps_counter;
static AsyncUpdate* logo_refresh = nullptr;
static AsyncUpdate* fps_refresh = nullptr;
static SDLLogo* logo = nullptr;
static std::string text_overlay;

const auto font_file = b::embed<"../common/assets/EMprint-Regular.ttf">();
const auto image_file = b::embed<"../common/assets/misu.png">();

#define WINDOW_WIDTH 1280u
#define WINDOW_HEIGHT 720u

static int window_size[2] = { WINDOW_WIDTH, WINDOW_HEIGHT };
static bool is_fullscreen = false;
static int fps_limit = 60;
static Uint64 fps_frame_ns = 1000000000ull / fps_limit;
static bool fps_show = true;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_Surface *surface = NULL;

    SDL_SetAppMetadata("SDL3 Test", "1.0", "com.lunaris.sdl3test");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("SDL3 Test", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    //SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    surface = SDL_LoadPNG_IO(SDL_IOFromConstMem(image_file.data(), image_file.size()), true);
    if (!surface) {
        SDL_Log("Couldn't load png: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    texture_width = surface->w;
    texture_height = surface->h;

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        SDL_Log("Couldn't create static texture: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_DestroySurface(surface);  /* done with this, the texture has a copy of the pixels now. */

    logo = new SDLLogo(renderer, texture, texture_width, texture_height);

    logo_refresh = new AsyncUpdate(
        std::chrono::milliseconds(1000 / 30),
        []() {
            logo->update_position(window_size[0], window_size[1]);
        }
    );

    fps_refresh = new AsyncUpdate(
        std::chrono::milliseconds(200),
        []() {
            text_overlay =
                "FPS: " + std::to_string(fps_counter.get_fps()) + "\n"
                "Resolution: " + std::to_string(window_size[0]) + "x" + std::to_string(window_size[1]) + "\n"
                "Fullscreen: " + std::string(is_fullscreen ? "true" : "false") + "\n"
                "FPS limit: " + (fps_limit > 0 ? std::to_string(fps_limit) : "unlimited") + "\n\n"
                "Press F11 to toggle fullscreen\n"
                "Press F3 to toggle this overlay\n"
                "Press F5 to change FPS limit\n"                
            ;
        }
    );

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    switch(event->type) {
    case SDL_EVENT_QUIT:
        return SDL_APP_SUCCESS;
    case SDL_EVENT_WINDOW_RESIZED:
        SDL_GetWindowSize(window, &window_size[0], &window_size[1]);
        break;
    case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
        is_fullscreen = true;
        break;
    case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
        is_fullscreen = false;
        break;
    case SDL_EVENT_KEY_DOWN:
        switch(event->key.scancode) {
        case SDL_SCANCODE_F11:
            std::cout << "Fullscreen toggle activated." << std::endl;
            if (SDL_SetWindowFullscreen(window, !is_fullscreen))
                is_fullscreen = !is_fullscreen;            
            break;
        case SDL_SCANCODE_F3:
            std::cout << "Toggling FPS overlay" << std::endl;
            fps_show = !fps_show;
            break;
        case SDL_SCANCODE_F5:            
            switch(fps_limit) {
            case 0: fps_limit = 30; break;
            case 30: fps_limit = 60; break;
            case 60: fps_limit = 120; break;
            case 120: fps_limit = 240; break;
            case 240: fps_limit = 500; break;
            case 500: fps_limit = 1000; break;
            default: fps_limit = 0; break;
            }

            fps_frame_ns = fps_limit > 0 ? 1000000000ull / fps_limit : 0;
            std::cout << "FPS limit set to " << fps_limit << " / " << fps_frame_ns << " ns" << std::endl;
            break;
        default:
            break;
        }
    default:
        break;
    }
    
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

void _iterate_draw_debug()
{
    std::stringstream ss(text_overlay);
    std::string line;

    for(int offset = 0; std::getline(ss, line); ++offset) {
        SDL_RenderDebugText(renderer, 4, 4 + 10 * offset, line.c_str());
    }
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    fps_counter.tick();
    const auto started_at = SDL_GetTicksNS();

    const double now = SDL_GetTicks() / 1e3;

    const auto r = static_cast<unsigned char>(127 + 80 * cos(now * 0.5));
    const auto g = static_cast<unsigned char>(127 + 80 * cos(now * 0.3 + 1.4));
    const auto b = static_cast<unsigned char>(127 + 80 * cos(now * 0.2 + 2.3));

    SDL_SetRenderDrawColor(renderer, r, g, b, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);


    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    if (fps_show) _iterate_draw_debug();

    logo->update_draw(fps_counter.get_fps());

    SDL_RenderPresent(renderer);  /* put it all on the screen! */


    const auto latest = SDL_GetTicksNS();
    const auto frame_time = latest - started_at + 70000ull; // small compensation for the logic here. FIX LATER

    if (fps_frame_ns > frame_time) {
        const auto delay = fps_frame_ns - frame_time;
        SDL_DelayNS(delay);
    }

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    if (logo_refresh) delete logo_refresh;
    if (fps_refresh) delete fps_refresh;
    if (logo) delete logo;
    SDL_DestroyTexture(texture);
}