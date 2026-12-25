#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/drop-spawn.h"
#include "../include/map.h"
#include "../include/file.h"
#include "../include/language.h"



extern int FileOpenItemKind(unsigned),FileOpenItemKind1(unsigned);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned),*memset(void *,int,unsigned);
extern char *strcpy(char *,const char *);
#endif
/* AddDropItemKind 0x488d8, 424 bytes */
void AddDropItemKind(unsigned kind,int selected,int x,int y) {
    int offset=0,header,length;
    struct DropSpawnRecord item;
    int limit;
    if(x<10)x=10;
    limit=cumap.width*20;
    if(limit-9<=x)x=limit-10;
    if(y<10)y=10;
    limit=cumap.height*20;
    if(limit-9<=y)y=limit-10;
    if(FileOpenItemKind(kind)) {
        unsigned char *data=FilePoint.data,*cursor=data-1,*row;
        int i,position,name_length;
        position=((data[1]+data[2]*256)>>2)*4+1;
        for(i=0;i<=selected;) {
            if(i>0)position+=*cursor;
            i++;cursor+=4;
        }
        offset=position;row=data+position;
        item.kind=row[0];item.grade=row[3];item.number=row[4];
        name_length=row[22]+row[23]*256;
        memset(item.name,0,40);
        if(name_length>=40 || row[1]+row[2]*256>=351) {strcpy(item.name,"Item NameLen Over");FileClose();}
        else {
            memcpy(item.name,row+24,name_length);FileClose();
            if(nLanguage) {
                int stride,start;
                FileOpenItemKind1(kind);data=FilePoint.data;
                memcpy(&header,data,4);
                stride=(data[4]+1)*4;start=header*stride;selected*=stride;
                memcpy(&length,data+selected+9,4);
                memcpy(&offset,data+selected+5,4);
                offset=start+5+offset;
                memset(item.name,0,40);
                if(length>40)strcpy(item.name,"Item NameLen Over");
                else memcpy(item.name,data+offset,length);
                FileClose();
            }
            AddDropItem(&item,x,y);
        }
    }
}
