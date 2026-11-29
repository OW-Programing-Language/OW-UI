#include "host.h"
#include <stdio.h>
#include <stdlib.h>

static int set_color(int32_t rgb) {
    return SDL_SetRenderDrawColor(owui_renderer,
        (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255, 255);
}

int32_t owui_begin(int32_t rgb) {
    if (!owui_renderer || set_color(rgb) != 0) return 0;
    return SDL_RenderClear(owui_renderer) == 0;
}

int32_t owui_rect(int32_t x, int32_t y, int32_t w, int32_t h, int32_t rgb) {
    if (!owui_renderer || w < 0 || h < 0) return 0;
    SDL_Rect rect = {x, y, w, h};
    if (set_color(rgb) != 0) return 0;
    return SDL_RenderFillRect(owui_renderer, &rect) == 0;
}

int32_t owui_present(void) {
    if (!owui_renderer) return 0;
    SDL_RenderPresent(owui_renderer);
    SDL_Delay(1);
    return 1;
}

int32_t owui_pixel(int32_t x, int32_t y, int32_t rgb) {
    if (!owui_renderer) return 0;
    int w, h;
    if (SDL_GetRendererOutputSize(owui_renderer, &w, &h) != 0) return 0;
    if (x < 0 || y < 0 || x >= w || y >= h) return 0;
    SDL_Rect rect = {x, y, 1, 1};
    uint8_t bytes[4];
    if (SDL_RenderReadPixels(owui_renderer, &rect, SDL_PIXELFORMAT_RGBA32, bytes, 4) != 0)
        return 0;
    return bytes[0] == ((rgb >> 16) & 255)
        && bytes[1] == ((rgb >> 8) & 255) && bytes[2] == (rgb & 255);
}

int32_t owui_require(int32_t ok) {
    if (!ok) { fprintf(stderr, "OW UI native assertion failed\n"); owui_close(); exit(1); }
    return 1;
}
