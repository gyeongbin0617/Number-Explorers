#include "app.h"
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
static FILE *open_utf8(const char *p,const wchar_t *mode){
    wchar_t w[1200];return MultiByteToWideChar(CP_UTF8,0,p,-1,w,1200)?_wfopen(w,mode):NULL;
}
#endif
static int clamp(int v,int lo,int hi){return v<lo?lo:v>hi?hi:v;}
static int wallet(int v){return clamp(v,0,COIN_CAP)/COIN_STEP*COIN_STEP;}
void save_load(App *a){
    Save s={.owned=1,.bg_owned=1,.music=50,.sfx=70,.motion=1,.legacy=1,.language=1,.coins=100};
    a->save=s;
#ifdef _WIN32
    FILE *f=open_utf8(a->save_path,L"r");
#else
    FILE *f=fopen(a->save_path,"r");
#endif
    if(!f)return;
    char line[1024],magic[48],trailing;
    int ver=0;
    if(!fgets(magic,sizeof(magic),f) || sscanf(magic,"369COZY_V%d %c",&ver,&trailing)!=1 ||
       ver<1 || ver>13 || !fgets(line,sizeof(line),f)){fclose(f);return;}
    const int lengths[]={0,14,15,17,22,24,20,20,20,20,18,20,21,22};
    int v[24]={0};char *p=line;
    for(int i=0;i<lengths[ver];i++){
        char *e;long n=strtol(p,&e,10);
        if(p==e || n<INT_MIN || n>INT_MAX){fclose(f);return;}v[i]=(int)n;p=e;
    }
    s.coins=ver==11?100:wallet(v[0]);
    if(ver==12){int retired=(v[1]&(1<<8)?1:0)+(v[1]&(1<<9)?1:0);s.coins=wallet(s.coins+retired*3000);}
    s.owned=(v[1]&255)|1;s.skin=v[2]>=0 && v[2]<SKINS?v[2]:0;
    s.music=clamp(v[3],0,100);s.sfx=clamp(v[4],0,100);
    s.motion=!!v[5];s.fullscreen=!!v[6];s.played=clamp(v[7],0,999999);s.wins=clamp(v[8],0,s.played);
    for(int i=0;i<4;i++)s.best[i]=clamp(v[9+i],0,INT_MAX);
    s.legacy=!!v[13];if(ver>=2)s.language=clamp(v[14],0,1);
    if(ver>=3){s.bg_owned=(v[15]&(ver>=12?63:15))|1;s.background=clamp(v[16],0,ver>=12?BACKDROPS-1:3);}
    if(ver==11)s.bg_owned=15; /* All four were freely selectable in 2.1. */
    if(ver>=10)s.tutorial_seen_mask=v[17]&255;else if(ver>=4)s.tutorial_seen_mask=v[19]&255;
    if(ver>=11){s.train_plays=clamp(v[18],0,999999);s.math_plays=clamp(v[19],0,999999);}
    if(ver>=12)s.times_plays=clamp(v[20],0,999999);
    if(ver==13)s.hanoi_plays=clamp(v[21],0,999999);
    for(int i=1;i<SKINS;i++){int done,need;if(catalog_unlocked(&s,i,&done,&need))s.owned|=1<<i;}
    if(!(s.owned&(1<<s.skin)))s.skin=0;
    if(!(s.bg_owned&(1<<s.background)))s.background=0;
    if(ver>=7 && fgets(line,sizeof(line),f)){
        int amount=0;if(sscanf(line,"%d",&amount)==1 && amount>=0 && amount<=(ver>=12?MAX_MISTAKES:32))
        for(int i=0;i<amount && fgets(line,sizeof(line),f);i++){
            MistakeNote n={0};
            int fields=sscanf(line,"%d %d %d %d %d %d %d %31s",&n.kind,&n.left,&n.right,&n.answer,&n.wrong,&n.reviewed,&n.source,n.given);
            if(fields!=(ver>=12?8:6) || n.kind<0 || n.kind>15 || n.left<0 || n.right<0 || n.right>9999 || n.answer<0 || n.wrong<1 || n.wrong>999 || n.reviewed<0 || n.reviewed>n.wrong)continue;
            if(ver<12){n.source=mistake_legacy_source(n.kind);strcpy(n.given,"?");}
            if(n.source<0 || n.source>SRC_OLD_SIDE || n.wrong==n.reviewed)continue;
            s.mistakes.note[s.mistakes.count++]=n;
        }
    }
    fclose(f);a->save=s;
}
bool save_write(App *a){
    if(a->test_mode)return true;
    char tmp[1100];snprintf(tmp,sizeof(tmp),"%s.tmp",a->save_path);
#ifdef _WIN32
    FILE *f=open_utf8(tmp,L"w");
#else
    FILE *f=fopen(tmp,"w");
#endif
    if(!f)return false;
    Save *s=&a->save;
    int n=fprintf(f,"369COZY_V13\n%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
        s->coins,s->owned,s->skin,s->music,s->sfx,s->motion,s->fullscreen,s->played,s->wins,
        s->best[0],s->best[1],s->best[2],s->best[3],s->legacy,s->language,s->bg_owned,s->background,
        s->tutorial_seen_mask,s->train_plays,s->math_plays,s->times_plays,s->hanoi_plays);
    if(n>=0)n=fprintf(f,"%d\n",s->mistakes.count);
    for(int i=0;n>=0 && i<s->mistakes.count;i++){
        MistakeNote *m=&s->mistakes.note[i];
        n=fprintf(f,"%d %d %d %d %d %d %d %s\n",m->kind,m->left,m->right,m->answer,m->wrong,m->reviewed,m->source,m->given[0]?m->given:"?");
    }
    int err=fclose(f);if(n<0 || err)return false;
#ifdef _WIN32
    wchar_t from[1200],to[1200];
    if(!MultiByteToWideChar(CP_UTF8,0,tmp,-1,from,1200) || !MultiByteToWideChar(CP_UTF8,0,a->save_path,-1,to,1200))return false;
    return MoveFileExW(from,to,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
    return rename(tmp,a->save_path)==0;
#endif
}
