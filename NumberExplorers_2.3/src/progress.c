#include "app.h"
#include <stdio.h>
static void bump(int *v){if(*v<999999)(*v)++;}
int rounds_total(const Save *s){return s->played+s->train_plays+s->times_plays+s->hanoi_plays;}
int earn_run(App *a,int activity,int rating){
    Save *s=&a->save;int value=0;
    switch(activity){
    case REWARD_CLAP:bump(&s->played);break;
    case REWARD_TRAIN:bump(&s->train_plays);break;
    case REWARD_TABLES:bump(&s->times_plays);break;
    case RUN_STUDY:bump(&s->math_plays);break;
    default:return 0;
    }
    if(activity!=RUN_STUDY)value=draw_reward(activity,rating,&a->reward_rng);
    if(value>COIN_CAP-s->coins)value=COIN_CAP-s->coins;
    s->coins+=value;
    for(int i=1;i<8;i++){int done,need;if(catalog_unlocked(s,i,&done,&need))s->owned|=1<<i;}
    return a->recent_reward=value;
}
int catalog_price(bool bg,int i){
    if(bg)return i>=0 && i<BACKDROPS?(i?BACKGROUND_PRICE:0):-1;
    return i>=0 && i<SKINS?((i==5 || i==6)?EARLY_SKIN_PRICE:0):-1;
}
bool catalog_unlocked(const Save *s,int i,int *done,int *need){
    static const int targets[]={0,3,3,3,6,6,6,12};
    *done=*need=0;if(i<0 || i>=SKINS)return false;
    *done=i==1||i==4?s->played:i==2||i==5?s->train_plays:i==3||i==6?s->math_plays+s->times_plays:rounds_total(s)-s->hanoi_plays+s->math_plays;
    *need=targets[i];return *done>=*need || (s->owned&(1<<i))!=0;
}
bool catalog_select(Save *s,bool bg,int id){
    int price=catalog_price(bg,id),done,need;if(price<0)return false;
    int *ownership=bg?&s->bg_owned:&s->owned;
    bool owns=bg?((*ownership&(1<<id))!=0):catalog_unlocked(s,id,&done,&need);
    if(!owns){if(price<=0 || s->coins<price)return false;s->coins-=price;}
    *ownership|=1<<id;if(bg)s->background=id;else s->skin=id;return true;
}
void reward_label(App *a,char *out,size_t n){
    snprintf(out,n,SAY(a,"이번 판 +%d코인  ·  보유 %d코인","+%d coins  /  Wallet: %d coins"),a->recent_reward,a->save.coins);
}
