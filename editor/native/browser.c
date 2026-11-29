#include <dirent.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define CAP 32
static char names[CAP][256];
static int count;
extern int32_t owedit_scene_begin(const char *,int32_t);
extern int32_t owui_text_utf8(const char *,int32_t,int32_t,int32_t,int32_t,int32_t);
static int suffix(const char *n,const char *s){
    size_t a=strlen(n),b=strlen(s);return a>=b&&!strcmp(n+a-b,s);
}
static int compare(const void *a,const void *b){return strcmp(a,b);}
int32_t owedit_assets_refresh(void){
    count=0;DIR *dir=opendir(".");if(!dir)return 0;
    struct dirent *entry;
    while(count<CAP&&(entry=readdir(dir))){
        const char *n=entry->d_name;
        if(n[0]=='.'||strlen(n)>=256)continue;
        if(!suffix(n,".owscene")&&!suffix(n,".png")&&!suffix(n,".obj")&&
           !suffix(n,".gltf")&&!suffix(n,".glb"))continue;
        strcpy(names[count++],n);
    }
    closedir(dir);qsort(names,count,sizeof names[0],compare);return count;
}
int32_t owedit_assets_count(void){return count;}
int32_t owedit_asset_label(int32_t index,int32_t x,int32_t y,int32_t w,int32_t h){
    if(index<0||index>=count)return 0;
    return owui_text_utf8(names[index],x,y,w,h,16777215);
}
int32_t owedit_asset_open(int32_t index){
    if(index<0||index>=count||!suffix(names[index],".owscene"))return 0;
    return owedit_scene_begin(names[index],0);
}
