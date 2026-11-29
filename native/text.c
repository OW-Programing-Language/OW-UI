#include "graphics.h"
#include "unicode.h"
extern int32_t ui_font_row(int32_t code,int32_t row);
#include <stddef.h>

static int lead(unsigned char c) { return (c & 0xc0) != 0x80; }
static int min(int a, int b) { return a < b ? a : b; }

int32_t owui_text_utf8(const char *text, int32_t x, int32_t y,
                      int32_t w, int32_t h, int32_t rgb) {
    if (!owgfx_window || !text || w < 1 || h < 1) return 0;
    if (ui_face) return owui_unicode_draw(text,x,y,w,h,rgb);
    int count = 0;
    for (const unsigned char *p = (const unsigned char *)text; *p; ++p) {
        if (lead(*p)) {
            if (++count > 1024) return 1; /* Too long to fit bounded UI. */
        }
    }
    if (count == 0 || w < 9 || h < 11) return 1;
    const int scale = min(3, min((w - 4) / (count * 6 - 1), (h - 4) / 7));
    if (scale < 1) return 1;
    int px = x + (w - (count * 6 - 1) * scale) / 2;
    const int py = y + (h - 7 * scale) / 2;
    for (const unsigned char *p = (const unsigned char *)text; *p; ++p) {
        if (!lead(*p)) continue;
        int code = *p < 128 ? *p : '?';
        if (code != ' ') {
            for (int row = 0; row < 7; ++row) {
                int bits = ui_font_row(code, row);
                for (int col = 0; col < 5; ++col)
                    if ((bits & (1 << (4 - col))) &&
                        !owgfx_rect(px + col * scale, py + row * scale, scale, scale, rgb))
                        return 0;
            }
        }
        px += 6 * scale;
    }
    return 1;
}
