#include "unicode.h"
FT_Library ui_ft;
FT_Face ui_face;
hb_font_t *ui_hb;

int32_t owui_font_close(void){
    if(ui_hb)hb_font_destroy(ui_hb);
    if(ui_face)FT_Done_Face(ui_face);
    if(ui_ft)FT_Done_FreeType(ui_ft);
    ui_hb=NULL;ui_face=NULL;ui_ft=NULL;
    return 1;
}
int32_t owui_font_open(const char *path){
    if(!path||!*path)return 0;
    FT_Library lib=NULL;FT_Face face=NULL;
    if(FT_Init_FreeType(&lib))return 0;
    if(FT_New_Face(lib,path,0,&face)){
        FT_Done_FreeType(lib);return 0;
    }
    hb_font_t *font=hb_ft_font_create_referenced(face);
    if(!font){FT_Done_Face(face);FT_Done_FreeType(lib);return 0;}
    owui_font_close();
    ui_ft=lib;ui_face=face;ui_hb=font;
    return 1;
}
