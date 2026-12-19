#include "SDL3/SDL_surface.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <cmath>
#include <cstdlib>
#include <cstring>

#include "src/frame_buffer_mngr.hpp"

#define FPS_TO_FRAMETIME_MS(fps) ( 1000u / fps )

constexpr uint32_t windowStartWidth = 1024;
constexpr uint32_t windowStartHeight = 768;
constexpr uint32_t BYTES_PER_PIXEL = 3;

// What we draw to the screen
static uint8_t frame_buffer[BYTES_PER_PIXEL * windowStartHeight * windowStartWidth];

SDL_AppResult SDL_Fail(){
    SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "Error %s", SDL_GetError());
    return SDL_APP_FAILURE;
}

int main(int argc, char * argv[]) {

    if (not SDL_Init(SDL_INIT_VIDEO)){
        return SDL_Fail();
    }
             
    SDL_Window* window = SDL_CreateWindow("SDL Minimal Sample", windowStartWidth, windowStartHeight, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (not window){
        return SDL_Fail();
    }
     
    SDL_SetWindowResizable(window, false);

    SDL_Surface * window_surface = SDL_GetWindowSurface(window);
    if (not window_surface) {
        return SDL_Fail();
    }
    
#if 0

    std::memset(frame_buffer, 0x3f, sizeof(frame_buffer));
    SDL_Surface * frame_buffer_surface =
        SDL_CreateSurfaceFrom(
            windowStartWidth, 
            windowStartHeight, 
            SDL_PIXELFORMAT_RGB24,
            frame_buffer, 
            windowStartWidth * BYTES_PER_PIXEL); 

    if (not frame_buffer_surface) {
        return SDL_Fail();
    }

#endif

    auto frame_buff_mngr = FrameBufferMngr(windowStartWidth, windowStartHeight, BYTES_PER_PIXEL);

    Vec3 bright_red{1.0f, 0.f, 0.f};
    const Vec3 purple{0.5f, 0.0f, 0.5f};

#if 0

    // Bright red almost horizontal
    frame_buff_mngr.draw_line({-0.25f, 0.0f}, {0.25f, 0.2f}, {1.0f, 0.f, 0.f});

    // Purple almost vertical
    frame_buff_mngr.draw_line({0.0f, 0.7f}, {-0.3f, -0.5f}, {0.5f, 0.0f, 0.5f});

#endif

    // Bright red almost horizontal
    frame_buff_mngr.draw_line({-0.25f, 0.0f}, {0.25f, 0.0f}, {1.0f, 0.f, 0.f});

    // Purple almost vertical
    frame_buff_mngr.draw_line({0.0f, 0.7f}, {0.0f, -0.5f}, {0.5f, 0.0f, 0.5f});

    SDL_Surface * frame_buffer_surface =
        SDL_CreateSurfaceFrom(
            windowStartWidth, 
            windowStartHeight, 
            SDL_PIXELFORMAT_RGB24,
            frame_buff_mngr.get_frame_buffer(), 
            windowStartWidth * BYTES_PER_PIXEL); 

    if (not frame_buffer_surface) {
        return SDL_Fail();
    }


    // print some information about the window
    SDL_ShowWindow(window);

    {
        int width, height, bbwidth, bbheight;
        SDL_GetWindowSize(window, &width, &height);
        SDL_GetWindowSizeInPixels(window, &bbwidth, &bbheight);
        SDL_Log("Window size: %ix%i", width, height);
        SDL_Log("Backbuffer size: %ix%i", bbwidth, bbheight);
        if (width != bbwidth){
            SDL_Log("This is a highdpi environment.");
        }
    }

    bool is_running = true;
    SDL_Event event;

    while (is_running) {

        uint64_t start_ticks = SDL_GetTicks();
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                is_running = false;
            }
        }
        
        SDL_BlitSurface(frame_buffer_surface, NULL, window_surface, NULL);
        SDL_UpdateWindowSurface(window);

        uint64_t end_ticks = SDL_GetTicks();
        uint64_t frame_duration = end_ticks - start_ticks;
        if (frame_duration < FPS_TO_FRAMETIME_MS(60)) {
            SDL_Delay(FPS_TO_FRAMETIME_MS(60) - frame_duration);
        }
    }


    SDL_DestroyWindow(window);
    SDL_DestroySurface(window_surface);
    SDL_DestroySurface(frame_buffer_surface);
    SDL_Quit();
    return 0;
}
