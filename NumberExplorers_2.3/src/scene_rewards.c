#include "scene_internal.h"
#include <stdio.h>

static void game_band(App *a,int y,const char *condition,int activity,int rating){
    RewardBand band=reward_band(activity,rating);char b[64];
    snprintf(b,sizeof(b),SAY(a,"%d~%d코인","%d–%d coins"),band.low,band.high);
    ui_text(a,condition,198,y,18,PLUM,false);
    ui_text(a,b,548,y,19,PLUM,true);
}
void guide_rewards(App *a){
    char b[125];
    guide_frame(a,SAY(a,"코인 보상표","Coin rewards"));
    ui_round(a,176,208,464,42,14,LAVENDER);
    ui_text(a,SAY(a,"숫자 게임  ·  한 판 완료","Number games  ·  Finish a round"),408,215,21,PLUM,true);
    ui_round(a,661,208,443,42,14,LAVENDER);
    ui_text(a,SAY(a,"하노이탑  ·  단계별 성공 보상","Hanoi  ·  Win rewards"),882,215,21,PLUM,true);
    ui_round(a,650,266,2,234,1,(SDL_Color){215,201,205,186});
    ui_text(a,SAY(a,"369 기본전 · 아이템전","369 Classic / Items"),197,261,18,MUTED,false);
    game_band(a,292,SAY(a,"마지막 수 1~10","Last number: 1–10"),REWARD_CLAP,10);
    game_band(a,323,SAY(a,"마지막 수 11 이상","Last number: 11+"),REWARD_CLAP,11);
    ui_round(a,195,360,420,1,0,(SDL_Color){210,193,202,180});
    ui_text(a,SAY(a,"구구단 · 숫자 기차","Times tables / Number train"),197,369,18,MUTED,false);
    game_band(a,400,SAY(a,"첫 시도에 맞힌 수 0~4개","First try: 0–4 correct"),REWARD_TRAIN,0);
    game_band(a,431,SAY(a,"첫 시도에 맞힌 수 5~7개","First try: 5–7 correct"),REWARD_TRAIN,5);
    game_band(a,462,SAY(a,"첫 시도에 맞힌 수 8개 이상","First try: 8+ correct"),REWARD_TRAIN,8);
    snprintf(b,sizeof(b),SAY(a,"입장료는 모두 %d코인","Entry: %d coins for any level"),HANOI_ENTRY_FEE);
    ui_text(a,b,684,261,19,PLUM,false);
    const SDL_Color colors[]={MINT,{250,216,149,255},LAVENDER};
    for(int i=0;i<HANOI_LEVEL_COUNT;i++){
        const HanoiPreset *p=hanoi_preset(i);int y=296+i*52;
        ui_round(a,682,y,88,36,12,colors[i]);ui_text(a,SAY(a,p->ko,p->en),726,y+4,18,PLUM,true);
        snprintf(b,sizeof(b),SAY(a,"기둥 %d · 고리 %d","%d rods · %d rings"),p->rods,p->disks);
        ui_text(a,b,790,y+5,17,MUTED,false);
        snprintf(b,sizeof(b),SAY(a,"%d코인","%d coins"),p->payout);ui_text(a,b,1039,y+3,20,PLUM,true);
    }
    ui_text(a,SAY(a,"실패·포기하면 보상은 0코인이에요.","No payout if you lose or leave."),684,458,18,MUTED,false);
    ui_round(a,176,505,928,47,13,(SDL_Color){238,232,241,221});
    ui_text(a,SAY(a,"숫자 게임 보상은 50코인 단위로 추첨해요. 학습·369 큰 수 연습·중도 종료는 보상이 없어요.","Number games draw in 50-coin steps. No rewards for study, 369 big-number practice or leaving early."),640,517,17,PLUM,true);
}
