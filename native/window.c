#include "host.h"
#include <stdio.h>
#include <stdlib.h>

SDL_Window *owui_window;
SDL_Renderer *owui_renderer;
static int mouse_x, mouse_y;
static uint32_t buttons;
static int running;

int32_t owui_close(void) {
    if (owui_renderer) SDL_DestroyRenderer(owui_renderer);
    if (owui_window) SDL_DestroyWindow(owui_window);
    owui_renderer = NULL; owui_window = NULL;
    running = 0; buttons = 0;
    SDL_Quit();
    return 1;
}

int32_t owui_open(int32_t w, int32_t h) {
    if (owui_window || w < 1 || h < 1 || w > 8192 || h > 8192) return 0;
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 0;
    owui_window = SDL_CreateWindow("OW UI / Native LLVM",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, 0);
    if (owui_window)
        owui_renderer = SDL_CreateRenderer(owui_window, -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (owui_window && !owui_renderer)
        owui_renderer = SDL_CreateRenderer(owui_window, -1, SDL_RENDERER_SOFTWARE);
    if (!owui_renderer) { fprintf(stderr, "%s\n", SDL_GetError()); owui_close(); return 0; }
    running = 1;
    return 1;
}

int32_t owui_poll(void) {
    SDL_Event e;
    if (!running) return 0;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) running = 0;
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) running = 0;
    }
    buttons = SDL_GetMouseState(&mouse_x, &mouse_y);
    return running;
}
int32_t owui_mouse_x(void) { return mouse_x; }
int32_t owui_mouse_y(void) { return mouse_y; }
int32_t owui_mouse_down(void) { return (buttons & SDL_BUTTON(SDL_BUTTON_LEFT)) != 0; }
