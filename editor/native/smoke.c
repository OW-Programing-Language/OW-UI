#include "graphics.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void glfw_error(int code,const char *message){
    fprintf(stderr,"GLFW error %d: %s\n",code,message?message:"unknown");
}
int32_t owedit_prepare(void){
    glfwSetErrorCallback(glfw_error);
    return 1;
}
int32_t owedit_smoke_mode(void){
    const char *v=getenv("OW_EDITOR_SMOKE");
    if(!v||strcmp(v,"1"))return 0;
    const unsigned char *renderer=glGetString(GL_RENDERER);
    const unsigned char *version=glGetString(GL_VERSION);
    printf("Editor GL: %s / %s\n",renderer?(const char*)renderer:"unknown",
        version?(const char*)version:"unknown");
    return 1;
}
int32_t owedit_pixel(int32_t x,int32_t y,int32_t rgb){
    if(!owgfx_window)return 0;
    int w,h,fw,fh;
    glfwGetWindowSize(owgfx_window,&w,&h);
    glfwGetFramebufferSize(owgfx_window,&fw,&fh);
    if(w<1||h<1||x<0||y<0||x>=w||y>=h)return 0;
    int ok=owgfx_pixel((int)((x+0.5)*fw/w),(int)((y+0.5)*fh/h),rgb);
    if(!ok)fprintf(stderr,"Pixel mismatch at %d,%d, expected %06x (window %dx%d, framebuffer %dx%d)\n",x,y,(unsigned)rgb,w,h,fw,fh);
    return ok;
}
