#include "scene_internal.h"
#include <stdio.h>
static const SDL_Color HONEY={251,207,123,255}, WOOD={151,120,110,255};
static const SDL_Color RINGS[]={{238,160,139,255},{245,203,126,255},{171,211,184,255},{167,204,222,255},{211,191,223,255},{235,184,202,255},{197,202,151,255}};
static void mini(App *a,int cx,int y){
    ui_round(a,cx-5,y,10,81,5,WOOD);
    for(int j=0;j<3;j++){int w=42+j*33;ui_round(a,cx-w/2,y+20+j*17,w,16,7,PLUM);ui_round(a,cx-w/2+2,y+22+j*17,w-4,12,5,RINGS[j]);}
    ui_round(a,cx-63,y+76,126,10,5,WOOD);
}
void extra_render(App *a){
    if(scene_back_header(a,SAY(a,"다음 놀이터","More games"),SINGLE))return;
    ui_text(a,SAY(a,"숫자 놀이 뒤에는 퍼즐 한 판!","A puzzle after the number games"),640,130,30,PLUM,true);
    for(int i=0;i<GAME_CARD_COUNT;i++){
        int x=GAME_CARD_X+i*GAME_CARD_GAP,mid=x+GAME_CARD_WIDTH/2;
        bool playable=i==0;char no[8];snprintf(no,sizeof(no),"%02d",i+4);
        ui_panel(a,x,GAME_CARD_Y,GAME_CARD_WIDTH,GAME_CARD_HEIGHT,CREAM);
        ui_round(a,x+23,219,60,36,16,playable?MINT:LAVENDER);
        ui_text(a,no,x+53,224,18,PLUM,true);
        ui_text(a,playable?SAY(a,"하노이탑","Tower of Hanoi"):SAY(a,"개발 중","Coming soon"),
                x+29,270,32,playable?PLUM:MUTED,false);
        if(playable){
            ui_text(a,SAY(a,"고리를 옮기는 퍼즐","A puzzle with rings"),x+29,323,20,MUTED,false);
            mini(a,mid,380);
            if(ui_button(a,SAY(a,"도전하기","Play"),x+27,540,332,54,CORAL,true)){
                app_go(a,HANOI_SETUP);return;
            }
        }else{
            SDL_Color quiet={235,229,223,255};
            ui_round(a,mid-40,388,80,59,18,quiet);
            for(int dot=-1;dot<=1;dot++)ui_round(a,mid-3+dot*13,414,7,7,3,MUTED);
            /* The two future games are labels, never mouse or keyboard targets. */
            ui_round(a,x+27,540,332,54,17,quiet);
            ui_text(a,SAY(a,"준비 중","Not open yet"),mid,554,20,MUTED,true);
        }
    }
    if(ui_button(a,SAY(a,"<   이전 놀이터","<   First playground"),439,633,295,52,LAVENDER,true))app_go(a,SINGLE);
    ui_text(a,"2 / 2",815,646,21,MUTED,true);
}
static void small_board(App *a,int x,int y,const HanoiPreset *p,SDL_Color tint){
    ui_round(a,x,y,291,93,17,tint);
    int span=233,dx=span/(p->rods-1),left=x+29,base=y+76;
    for(int i=0;i<p->rods;i++)ui_round(a,left+dx*i-2,base-56,5,58,2,WOOD);
    for(int d=p->disks;d>=1;d--){
        int w=13+5*d,top=base-(p->disks-d+1)*7;
        ui_round(a,left-w/2,top,w,7,3,PLUM);ui_round(a,left-w/2+1,top+1,w-2,5,2,RINGS[d-1]);
    }
    ui_round(a,x+10,base,271,5,2,WOOD);
}
static void setup(App *a){
    if(scene_back_header(a,SAY(a,"하노이탑","Tower of Hanoi"),EXTRA_GAMES))return;
    char b[132];
    ui_text(a,SAY(a,"어느 탑에 도전할까?","Which tower will you try?"),640,120,34,PLUM,true);
    ui_text(a,SAY(a,"난이도를 고르고 마지막 기둥으로 고리를 옮겨요.","Pick a level, then move all rings to the last rod."),640,172,20,MUTED,true);
    SDL_Color tones[]={MINT,HONEY,LAVENDER};
    for(int i=0;i<HANOI_LEVEL_COUNT;i++){
        const HanoiPreset *p=hanoi_preset(i);int x=74+i*384,mid=x+180;
        bool on=(int)a->tower_level==i;
        if(ui_button(a,"",x,219,360,313,on?(SDL_Color){252,244,220,255}:CREAM,true)){a->tower_level=(HanoiLevel)i;on=true;}
        ui_round(a,x+20,238,56,31,12,tones[i]);ui_text(a,(const char*[]){"01","02","03"}[i],x+48,243,16,PLUM,true);
        ui_text(a,SAY(a,p->ko,p->en),x+21,278,32,PLUM,false);
        if(on){ui_round(a,x+246,238,92,31,12,PLUM);ui_text(a,SAY(a,"선택됨","Selected"),x+292,242,15,CREAM,true);}
        small_board(a,x+34,339,p,tones[i]);
        snprintf(b,sizeof(b),SAY(a,"기둥 %d개  ·  고리 %d개","%d rods  /  %d rings"),p->rods,p->disks);
        ui_text(a,b,mid,448,22,PLUM,true);
        snprintf(b,sizeof(b),SAY(a,"성공 보상  %d코인","Win: %d coins"),p->payout);
        ui_text(a,b,mid,489,19,MUTED,true);
    }
    const HanoiPreset *p=hanoi_preset(a->tower_level);
    int best=hanoi_minimum(p->disks,p->rods);
    snprintf(b,sizeof(b),p->optimal_only?SAY(a,"%s  ·  %d회 안에 완성","%s  /  Finish in %d moves"):SAY(a,"%s  ·  최소 %d회, 이동 제한 없음","%s  /  Minimum %d moves, no limit"),SAY(a,p->ko,p->en),best);
    ui_text(a,b,81,568,23,PLUM,false);
    ui_text(a,p->optimal_only?SAY(a,"힌트와 되돌리기 없이 도전해요.","Play without hints or undo."):SAY(a,"힌트와 되돌리기를 쓸 수 있어요.","Hints and undo are available."),82,611,18,MUTED,false);
    bool can=a->save.coins>=HANOI_ENTRY_FEE;
    snprintf(b,sizeof(b),can?SAY(a,"%d코인 내고 시작","Play for %d coins"):SAY(a,"입장에 %d코인 필요","%d coins needed to play"),HANOI_ENTRY_FEE);
    if(ui_button(a,b,775,568,427,63,CORAL,can))tower_start(a);
    ui_text(a,can?SAY(a,"실패하거나 중간에 나가면 입장료는 돌아오지 않아요.","No entry refund if you lose or leave early."):SAY(a,"369, 구구단, 숫자 기차에서 코인을 모아요.","Earn coins in 369, Times Tables or Number Train."),988,648,16,MUTED,true);
}
static void select_rod(App *a,int id){
    Hanoi *h=&a->tower;if(!a->tower_active || id<0 || id>=h->rods)return;
    if(h->selected<0){if(h->count[id])h->selected=id;else app_message(a,SAY(a,"고리가 있는 기둥을 먼저 골라요.","Choose a rod with a ring first."));return;}
    if(id==h->selected){h->selected=-1;return;}
    int from=h->selected;
    if(h->count[id] && h->peg[from][h->count[from]-1]>h->peg[id][h->count[id]-1]){
        app_message(a,SAY(a,"큰 고리는 작은 고리 위에 놓지 못해요.","A large ring cannot sit on a smaller ring."));return;
    }
    tower_move(a,from,id);
}
void tower_key(App *a,SDL_Keycode k){
    if(!a->tower_active)return;
    if(k>=SDLK_1 && k<=SDLK_5){select_rod(a,(int)(k-SDLK_1));return;}
    if(a->tower_limit)return;
    if(k==SDLK_u)hanoi_undo(&a->tower);
    if(k==SDLK_h){int f,t;if(hanoi_hint(&a->tower,&f,&t)){a->tower.hint_from=f;a->tower.hint_to=t;}}
}
static void board(App *a){
    if(scene_back_header(a,SAY(a,"하노이탑","Tower of Hanoi"),HANOI_SETUP))return;
    Hanoi *h=&a->tower;const HanoiPreset *p=hanoi_preset(a->tower_level);char b[150];
    ui_panel(a,56,132,1168,518,CREAM);
    snprintf(b,sizeof(b),SAY(a,"%s  ·  마지막 기둥으로!","%s  /  To the last rod!"),SAY(a,p->ko,p->en));
    ui_text(a,b,93,157,29,PLUM,false);
    snprintf(b,sizeof(b),SAY(a,"이동 %d회   /   최소 %d회","Moves: %d   /   Minimum: %d"),h->moves,hanoi_minimum(h->disks,h->rods));
    ui_text(a,b,772,169,20,PLUM,true);
    if(a->tower_limit)snprintf(b,sizeof(b),SAY(a,"남은 이동 %d회","%d moves left"),a->tower_limit-h->moves);
    else snprintf(b,sizeof(b),"%s",SAY(a,"이동 제한 없음","Unlimited moves"));
    ui_round(a,971,158,206,40,16,a->tower_limit?CORAL:MINT);ui_text(a,b,1074,166,17,PLUM,true);
    const char *msg=SAY(a,"옮길 기둥을 누르고, 놓을 기둥을 눌러요.","Choose the source rod, then the destination rod.");
    if(h->hint_from>=0){snprintf(b,sizeof(b),SAY(a,"힌트: %d번에서 %d번 기둥으로!","Hint: rod %d to rod %d."),h->hint_from+1,h->hint_to+1);msg=b;}
    if(h->selected>=0){snprintf(b,sizeof(b),SAY(a,"%d번 기둥의 고리를 어디에 놓을까?","Where should the ring on rod %d go?"),h->selected+1);msg=b;}
    if(!a->tower_active)msg=a->tower_result>0?SAY(a,"성공! 모든 고리가 도착했어요.","Solved! All the rings arrived."):SAY(a,"이동 횟수를 모두 썼어요.","No moves left this round.");
    ui_text(a,msg,640,224,24,PLUM,true);
    int cell=1040/h->rods;
    for(int p=0;p<h->rods;p++){
        int cx=120+cell*p+cell/2,w=cell-22;
        if(h->selected==p || h->hint_from==p || h->hint_to==p)ui_round(a,cx-w/2,270,w,222,18,h->selected==p?LAVENDER:(SDL_Color){250,235,191,255});
        ui_round(a,cx-6,282,12,190,6,WOOD);ui_round(a,cx-w/2,468,w,14,6,WOOD);
        for(int i=0;i<h->count[p];i++){int d=h->peg[p][i],rw=35+(w-48)*d/7,y=444-i*24;
            ui_round(a,cx-rw/2,y,rw,23,8,PLUM);ui_round(a,cx-rw/2+2,y+2,rw-4,19,6,RINGS[d-1]);
            snprintf(b,sizeof(b),"%d",d);ui_text(a,b,cx,y,16,PLUM,true);}
        if(a->click && a->tower_active && a->mx>=cx-w/2 && a->mx<cx+w/2 && a->my>=270 && a->my<=487){a->click=false;select_rod(a,p);}
        snprintf(b,sizeof(b),SAY(a,"%d번 기둥","Rod %d"),p+1);
        if(ui_button(a,b,cx-w/2,495,w,44,h->selected==p?CORAL:CREAM,a->tower_active))select_rod(a,p);
    }
    if(!a->tower_active){
        snprintf(b,sizeof(b),SAY(a,"보상 %d코인   ·   입장료 포함 %+d코인","Payout: %d coins   /   Net %+d coins"),a->tower_payout,a->tower_payout-HANOI_ENTRY_FEE);
        ui_text(a,b,403,579,22,PLUM,true);
        if(a->tower_result>0 && a->tower_payout<p->payout)ui_text(a,SAY(a,"지갑 한도까지 지급했어요.","Your wallet reached its limit."),403,614,16,MUTED,true);
        if(ui_button(a,SAY(a,"다시 도전","Set up again"),790,572,330,49,MINT,true))back_request(a,HANOI_SETUP);
    }else{
        snprintf(b,sizeof(b),SAY(a,"입장료 %d코인  ·  성공 보상 %d코인","Entry: %d coins  /  Win: %d coins"),HANOI_ENTRY_FEE,p->payout);
        ui_text(a,b,117,585,19,MUTED,false);
        if(!a->tower_limit){
            if(ui_button(a,SAY(a,"한 수 되돌리기 [U]","Undo [U]"),654,573,245,47,LAVENDER,h->history_count>0))tower_key(a,SDLK_u);
            if(ui_button(a,SAY(a,"힌트 [H]","Hint [H]"),920,573,209,47,MINT,true))tower_key(a,SDLK_h);
        }else ui_text(a,SAY(a,"어려움  ·  힌트와 되돌리기 없음","Hard  /  No hints or undo"),924,585,18,MUTED,true);
    }
}
void tower_render(App *a){if(a->scene==HANOI_SETUP)setup(a);else board(a);}
