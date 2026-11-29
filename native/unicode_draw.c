#include "unicode.h"
#include "graphics.h"
int owui_fit(hb_buffer_t *,const char *,int,int);
static int glyph(FT_UInt id,int x,int baseline,int left,int top,int right,int bottom,int rgb){
    if(FT_Load_Glyph(ui_face,id,FT_LOAD_TARGET_MONO))return 0;
    if(FT_Render_Glyph(ui_face->glyph,FT_RENDER_MODE_MONO))return 0;
    FT_GlyphSlot slot=ui_face->glyph;FT_Bitmap *bm=&slot->bitmap;
    for(unsigned int row=0;row<bm->rows;row++){
        int y=baseline-slot->bitmap_top+(int)row;
        if(y<top||y>=bottom)continue;
        int offset=bm->pitch>=0?(int)row*bm->pitch:((int)bm->rows-1-(int)row)*(-bm->pitch);
        const unsigned char *bits=bm->buffer+offset;
        for(unsigned int col=0;col<bm->width;col++){
            int px=x+slot->bitmap_left+(int)col;
            if(px>=left&&px<right&&(bits[col/8]&(128>>(col%8))))
                if(!owgfx_rect(px,y,1,1,rgb))return 0;
        }
    }
    return 1;
}
int32_t owui_unicode_draw(const char *label,int x,int y,int w,int h,int rgb){
    if(!ui_face||!label||w<1||h<1)return 0;
    if(!*label)return 1;
    hb_buffer_t *buf=hb_buffer_create();
    int advance=owui_fit(buf,label,w,h);
    if(advance<0){hb_buffer_destroy(buf);return 1;}
    unsigned int count=0;
    hb_glyph_info_t *info=hb_buffer_get_glyph_infos(buf,&count);
    hb_glyph_position_t *pos=hb_buffer_get_glyph_positions(buf,&count);
    int pen=(x*64+(w*64-advance)/2);
    int height=ui_face->size->metrics.height/64;
    int baseline=y+(h-height)/2+ui_face->size->metrics.ascender/64;
    int ok=1;
    for(unsigned int i=0;i<count&&ok;i++){
        ok=glyph(info[i].codepoint,(pen+pos[i].x_offset)/64,baseline-pos[i].y_offset/64,
            x,y,x+w,y+h,rgb);
        pen+=pos[i].x_advance;
    }
    hb_buffer_destroy(buf);return ok;
}
