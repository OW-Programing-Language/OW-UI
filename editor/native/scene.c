#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#ifdef _WIN32
#include <windows.h>
#endif
static int replace_scene(const char *from,const char *to){
#ifdef _WIN32
    return MoveFileExA(from,to,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
    return rename(from,to)==0;
#endif
}
static FILE *file;
static char target[256],temp[272];
static int writing,remaining;

int32_t owedit_scene_begin(const char *path,int32_t save){
    if(file||!path||!*path||strlen(path)>=sizeof target)return 0;
    strcpy(target,path);snprintf(temp,sizeof temp,"%s.tmp",path);
    writing=save;remaining=1668;
    file=fopen(save?temp:target,save?"wb":"rb");if(!file)return 0;
    if(save){if(fputs("OWSCENE 1\n",file)>=0)return 1;}
    else {char header[32];if(fgets(header,sizeof header,file)&&strcmp(header,"OWSCENE 1\n")==0)return 1;}
    fclose(file);file=NULL;if(save)remove(temp);return 0;
}
int32_t owedit_scene_write(int32_t value){
    if(!file||!writing||remaining<1)return 0;
    if(fprintf(file,"%d\n",(int)value)<0)return 0;
    remaining--;return 1;
}
int32_t owedit_scene_read(void){
    if(!file||writing||remaining<1)return INT32_MIN;
    char line[64],*end;
    if(!fgets(line,sizeof line,file))return INT32_MIN;
    long long value=strtoll(line,&end,10);
    if(end==line||strcmp(end,"\n")||value<=INT32_MIN||value>INT32_MAX)return INT32_MIN;
    remaining--;return (int32_t)value;
}
int32_t owedit_scene_end(int32_t commit){
    if(!file)return 0;
    int ok=commit&&remaining==0;
    if(!writing&&ok&&fgetc(file)!=EOF)ok=0;
    if(fclose(file)!=0)ok=0;
    file=NULL;
    if(writing){if(ok&&!replace_scene(temp,target))ok=0;if(!ok)remove(temp);}
    return ok;
}
