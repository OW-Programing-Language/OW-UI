#include "unicode.h"
#include <string.h>
int owui_shape(hb_buffer_t *buffer,const char *label,int size){
    if(FT_Set_Pixel_Sizes(ui_face,0,size))return -1;
    hb_ft_font_changed(ui_hb);
    hb_buffer_clear_contents(buffer);
    hb_buffer_add_utf8(buffer,label,-1,0,-1);
    hb_buffer_guess_segment_properties(buffer);
    hb_shape(ui_hb,buffer,NULL,0);
    unsigned int n=0;
    hb_glyph_position_t *pos=hb_buffer_get_glyph_positions(buffer,&n);
    int advance=0;
    for(unsigned int i=0;i<n;i++)advance+=pos[i].x_advance;
    return advance;
}
int owui_fit(hb_buffer_t *buffer,const char *label,int w,int h){
    if(strlen(label)>4096)return -1;
    int size=h-4;if(size>28)size=28;
    for(;size>=8;size--){
        int advance=owui_shape(buffer,label,size);
        if(advance>=0&&advance<=(w-4)*64&&
            ui_face->size->metrics.height<=(h-4)*64)return advance;
    }
    return -1;
}
