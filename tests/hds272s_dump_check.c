// Host-only. Compile with src/cal.c and src/model.c, using -Isrc.
// Pass a local 512 KiB MCU backup. Never commit the backup.
#include <stdio.h>
#include <string.h>
#include "cal.h"
#include "model.h"
int main(int argc,char **argv){
    uint8_t rec[CAL_REC_LEN];
    FILE *f=argc==2?fopen(argv[1],"rb"):NULL;
    if(!f || fseek(f,0,SEEK_END) || ftell(f)!=524288 ||
        fseek(f,REC_BASE-0x08000000UL,SEEK_SET) || fread(rec,1,sizeof rec,f)!=sizeof rec) return 2;
    fclose(f);
    struct model m={0};
    model_parse(rec,&m);
    unsigned bad=cal_check(rec);
    printf("Model=%s known=%d generator=%d panel=%d,%d cal_check=0x%x\n",m.name,m.known,m.gen,rec[124],rec[125],bad);
    return bad || !m.known || !m.gen || strcmp(m.name,"HDS272S");
}
