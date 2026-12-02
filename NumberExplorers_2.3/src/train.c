#include "train.h"
#include "number_range.h"
#include <stdbool.h>
#include <string.h>
static unsigned roll(Train *t){unsigned x=t->rng;x^=x<<13;x^=x>>17;x^=x<<5;return t->rng=x;}
static int pick(Train *t,int lo,int hi){return lo+(int)(roll(t)%(unsigned)(hi-lo+1));}
static void options(Train *t){
    t->answer=t->values[t->blank[t->filled]];t->options[0]=t->answer;
    int lo=t->answer<5?0:t->answer-5,hi=t->answer>NUMBER_MAX-5?NUMBER_MAX:t->answer+5;
    for(int i=1;i<3;i++){int n;do{n=pick(t,lo,hi);}while(n==t->answer || (i==2 && n==t->options[1]));t->options[i]=n;}
    for(int i=2;i>0;i--){int j=pick(t,0,i),a=t->options[i];t->options[i]=t->options[j];t->options[j]=a;}
}
/* Only hide two cars when the remaining cars determine both answers under our four rule families. */
static bool unique_pair(const Train *t,int a,int b){
    for(int type=0;type<4;type++)for(int step=1;step<=10;step++){
        int max=type==3?10:type==1?2:1;
        for(int extra=1;extra<=max;extra++){
            if(type==2 && step<6)continue;
            int v[6];train_rule_build(t->start,t->negative?-1:1,type,step,extra,v);
            if(v[a]==t->values[a] && v[b]==t->values[b])continue;
            bool fits=true;
            for(int k=1;k<6;k++)if(k!=a && k!=b && v[k]!=t->values[k]){fits=false;break;}
            if(fits)return false;
        }
    }
    return true;
}
void train_question(Train *t){
    if(t->stage>=TRAIN_STAGES)return;
    t->negative=pick(t,0,1);
    t->type=t->level==0?0:t->level==1?pick(t,0,1):pick(t,0,3);
    t->extra=t->type==3?pick(t,2,10):t->type==1?pick(t,1,2):1;
    t->step=t->type==2?pick(t,6,10):pick(t,1,t->level==0?4:10);
    if(t->type==3 && t->extra==t->step)t->extra=t->step==10?9:t->step+1;
    int v[6];train_rule_build(0,1,t->type,t->step,t->extra,v);
    int hi=t->level==0?30:NUMBER_MAX;
    t->start=pick(t,0,hi-v[5])+(t->negative?v[5]:0);
    train_rule_build(t->start,t->negative?-1:1,t->type,t->step,t->extra,t->values);
    t->blank_count=t->level==2?2:1;
    if(t->blank_count==1)t->blank[0]=pick(t,1,5);
    else{
        static const int pair[][2]={{1,2},{1,3},{1,4},{1,5},{2,3},{2,4},{2,5},{3,4},{3,5},{4,5}};
        int start=pick(t,0,9);t->blank[0]=4;t->blank[1]=5;
        for(int k=0;k<10;k++){const int *p=pair[(start+k)%10];if(unique_pair(t,p[0],p[1])){t->blank[0]=p[0];t->blank[1]=p[1];break;}}
    }
    t->filled=t->solved=t->attempts=t->station_misses=0;options(t);
}
void train_start_level(Train *t,int level,unsigned seed){
    memset(t,0,sizeof(*t));t->level=level<0?0:level>2?2:level;t->rng=seed?seed:1234567u;train_question(t);
}
int train_choose(Train *t,int slot){
    if(t->stage>=TRAIN_STAGES || t->solved || slot<0 || slot>=3)return -1;
    t->attempts++;
    if(t->options[slot]!=t->answer){t->missed++;t->station_misses++;return 0;}
    if(++t->filled==t->blank_count){t->solved=1;if(!t->station_misses)t->clean_stations++;return 1;}
    t->attempts=0;options(t);return 2;
}
void train_next(Train *t){if(t->solved && t->stage<TRAIN_STAGES){t->stage++;train_question(t);}}
int train_note_kind(const Train *t){return 10+t->blank[t->filled];}
int train_note_rule(const Train *t){
    int mode=t->type*2+t->negative;
    return t->step==10?8000+mode*100+t->extra:mode*1000+t->step*100+t->extra;
}
