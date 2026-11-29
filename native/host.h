#ifndef OW_UI_HOST_H
#define OW_UI_HOST_H
#include <SDL.h>
#include <stdint.h>

extern SDL_Window *owui_window;
extern SDL_Renderer *owui_renderer;
int32_t owui_open(int32_t width, int32_t height);
int32_t owui_close(void);
int32_t owui_poll(void);
int32_t owui_mouse_x(void);
int32_t owui_mouse_y(void);
int32_t owui_mouse_down(void);
int32_t owui_begin(int32_t rgb);
int32_t owui_rect(int32_t x, int32_t y, int32_t w, int32_t h, int32_t rgb);
int32_t owui_text_utf8(const char *text, int32_t x, int32_t y,
                      int32_t w, int32_t h, int32_t rgb);
int32_t owui_present(void);
int32_t owui_pixel(int32_t x, int32_t y, int32_t rgb);
int32_t owui_require(int32_t ok);

/* Implemented by the OW-generated LLVM module, not C. */
int32_t ui_font_row(int32_t code, int32_t row);
#endif
