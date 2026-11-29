#ifndef OWUI_UNICODE_H
#define OWUI_UNICODE_H
#include <stdint.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <hb.h>
#include <hb-ft.h>
extern FT_Library ui_ft;
extern FT_Face ui_face;
extern hb_font_t *ui_hb;
int32_t owui_font_open(const char *path);
int32_t owui_font_close(void);
int32_t owui_unicode_draw(const char *label,int x,int y,int w,int h,int rgb);
#endif
