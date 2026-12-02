#include "scene_internal.h"
#include <stdio.h>
static SDL_Color mode_color(int m) {
    return m==0?CORAL:m==1?MINT:m==2?LAVENDER:(SDL_Color){240,199,122,255};
}
void scene_lobby(App *a){
    if(scene_back_header(a,"NUMBER EXPLORERS",TITLE))return;
    ui_panel(a,46,131,414,516,CREAM);
    ui_round(a,96,159,314,40,18,LAVENDER);
    ui_text(a,SAY(a,"나의 탐험대원","MY EXPLORER"),253,167,19,PLUM,true);
    ui_avatar(a,a->save.skin,128,218,250,true,true);
    ui_text(a,scene_friend_name(a->save.skin),253,484,30,PLUM,true);
    char b[96];snprintf(b,sizeof(b),SAY(a,"게임 %d판 완료","%d games finished"),rounds_total(&a->save));
    ui_text(a,b,253,552,21,MUTED,true);
    if(ui_button(a,"INVENTORY",102,582,301,45,LAVENDER,true)){app_go(a,INVENTORY);return;}
    ui_panel(a,484,131,749,516,CREAM);
    ui_text(a,SAY(a,"오늘은 뭐 할까?","What shall we do?"),529,155,34,PLUM,false);
    const char *title[]={SAY(a,"게임","Games"),SAY(a,"학습","Learning"),SAY(a,"오답노트","Mistake notebook")};
    char n[90];snprintf(n,sizeof(n),SAY(a,"모드별로 보기  ·  %d문제","Browse by mode  /  %d entries"),mistake_count(&a->save.mistakes,-1));
    const char *sub[]={SAY(a,"369  ·  구구단  ·  숫자 기차","369  /  Times tables  /  Number train"),SAY(a,"숫자 넘기기  ·  100 이하 사칙연산","Count at your pace  /  Arithmetic to 100"),n};
    SDL_Color colors[]={CORAL,MINT,LAVENDER};
    for(int i=0;i<3;i++){
        int y=237+i*101;
        if(ui_button(a,title[i],523,y,216,69,colors[i],true)){
            app_go(a,(Scene[]){SINGLE,STUDY_HUB,REVIEW}[i]);return;
        }
        ui_text(a,sub[i],763,y+22,18,PLUM,false);
    }
    if(ui_button(a,"SETTINGS",524,564,285,49,CREAM,true)){a->settings_back=LOBBY;app_go(a,SETTINGS);return;}
    if(ui_button(a,"QUIT",844,564,343,49,CREAM,true))request_leave(a,LEAVE_APP,TITLE);
}
static void enter_main_game(App *a,int which){
    if(which==0){a->chosen=CLASSIC;if(!(a->save.tutorial_seen_mask&1))app_go(a,TUTORIAL);else app_go(a,SETUP);}
    else if(which==1){a->learn_kind=GAME_TABLES;a->show_table=false;app_go(a,LEARN_SETUP);}
    else train_begin(a);
}
void scene_tutorial(App *a){
    if(scene_back_header(a,SAY(a,"369 첫걸음","Meet 369"),SINGLE))return;
    ui_panel(a,120,138,1040,508,CREAM);
    ui_text(a,SAY(a,"박수를 쳐도 숫자는 한 칸씩!","Clap or count, the numbers keep going!"),640,170,32,PLUM,true);
    const char *labels[]={"7","8","9","10"};
    for(int i=0;i<4;i++){int x=246+i*208;
        ui_round(a,x,280,157,130,27,i==2?CORAL:MINT);ui_text(a,labels[i],x+78,289,51,PLUM,true);
        ui_text(a,i==2?SAY(a,"박수!","Clap!"):SAY(a,"숫자","Say it"),x+78,363,19,PLUM,true);
        if(i<3)ui_text(a,"›",x+181,317,32,PLUM,true);
    }
    ui_text(a,SAY(a,"9 자리에 박수 한 번. 다음 수는 10이에요.","One clap stands for 9. The next number is 10."),640,449,24,PLUM,true);
    if(ui_button(a,"LET'S GO",398,539,484,65,MINT,true)){
        a->save.tutorial_seen_mask|=1;if(!save_write(a))app_message(a,"Could not save progress. Check folder access.");
        app_go(a,SETUP);
    }
}
void scene_single(App *a){
    if(scene_back_header(a,SAY(a,"게임","Games"),LOBBY))return;
    ui_text(a,SAY(a,"어떤 숫자 놀이를 해 볼까?","Choose a number game"),640,126,27,MUTED,true);
    const char *names[]={SAY(a,"369 박수 게임","369 Clap"),SAY(a,"구구단을 외우자","Times Table Jam"),SAY(a,"숫자 기차","Number Train")};
    const char *desc[]={SAY(a,"숫자 대신 짝! 다음 수는?","Count and clap in turn"),SAY(a,"한 단씩, 아홉 문제!","One table, nine beats"),SAY(a,"빈칸에 숨은 수를 찾아요","Find the missing numbers")};
    for(int i=0;i<GAME_CARD_COUNT;i++){
        int x=GAME_CARD_X+i*GAME_CARD_GAP;SDL_Color accent=mode_color(i);
        ui_panel(a,x,GAME_CARD_Y,GAME_CARD_WIDTH,GAME_CARD_HEIGHT,CREAM);
        ui_round(a,x+23,219,60,36,16,accent);ui_text(a,(const char*[]){"01","02","03"}[i],x+53,224,18,PLUM,true);
        ui_text(a,names[i],x+29,270,32,PLUM,false);
        ui_text(a,desc[i],x+29,323,20,MUTED,false);
        ui_round(a,x+27,386,332,72,16,accent);
        ui_text(a,(const char*[]){"7   8   9   10","3 × 4 = ?","2    4    ?    8"}[i],x+193,398,31,PLUM,true);
        if(i==2){
            for(int k=0;k<3;k++)
                if(ui_button(a,(const char*[]){"EASY","NORMAL","HARD"}[k],x+24+114*k,477,106,41,a->train_level==k?LAVENDER:CREAM,true))a->train_level=k;
        }else ui_text(a,i==0?SAY(a,"기본전 / 아이템전","Classic / Items"):SAY(a,"2단부터 9단까지","Tables 2 through 9"),x+193,486,18,MUTED,true);
        if(ui_button(a,"START",x+27,540,332,54,accent,true)){enter_main_game(a,i);return;}
    }
    ui_text(a,"1 / 2",474,646,21,MUTED,true);
    if(ui_button(a,SAY(a,"다음 놀이터   >","Next playground   >"),536,633,302,52,MINT,true))app_go(a,EXTRA_GAMES);
}

void scene_setup(App *a) {
    if (scene_back_header(a, "SETUP", SINGLE))
        return;
    ui_panel(a, 45, 128, 482, 523, CREAM);
    ui_text(a, mode_name(a->chosen), 286, 153, 33, PLUM, true);
    ui_avatar(a,a->save.skin,185,245,200,true,true);
    char start_label[110];
    snprintf(start_label,sizeof(start_label),a->match_start==1?SAY(a,"시작 수  1  ·  정규전  >","Start at 1  /  Regular  >"):SAY(a,"시작 수  %d  ·  연습  >","Start at %d  /  Practice  >"),a->match_start);
    if(ui_button(a,start_label,80,466,411,50,LAVENDER,true)){
        a->match_start=a->match_start==1?91:a->match_start==91?991:a->match_start==991?9991:1;
    }
    ui_text(a,a->match_start==1?SAY(a,"1부터 차례대로 만까지","Count from 1 up to 10,000"):SAY(a,"큰 수 연습 · 판수와 코인 제외","Big-number practice · no coins or run credit"),286,536,17,MUTED,true);
    ui_text(a,"Clap for every 3, 6 and 9!",286,214,22,PLUM,true);
    ui_text(a,
            a->chosen == ITEMS ? "Items + an event every 12 turns" : "13: one clap / 33: two claps",
            286, 584, 20, PLUM, true);
    ui_panel(a, 560, 128, 675, 523, CREAM);
    ui_text(a, "SETUP", 595, 154, 18, MUTED, false);
    ui_text(a, "Bot friends", 595, 207, 24, PLUM, false);
    if (ui_button(a, "-", 955, 200, 55, 47, CREAM, true))
        a->players = a->players > 2 ? a->players - 1 : 8;
    char text[70];
    snprintf(text, sizeof(text), "%d", a->players - 1);
    ui_text(a, text, 1070, 207, 25, PLUM, true);
    if (ui_button(a, "+", 1130, 200, 55, 47, CREAM, true))
        a->players = a->players < 8 ? a->players + 1 : 2;
    ui_text(a, "Difficulty", 595, 301, 24, PLUM, false);
    const char *d[] = {"EASY", "NORMAL", "HARD"};
    if (ui_button(a, d[a->difficulty], 953, 294, 233, 52, LAVENDER, true))
        a->difficulty = (a->difficulty + 1) % 3;
    ui_text(a, "Input", 595, 399, 24, PLUM, false);
    if (ui_button(a, a->input ? "TYPE + ENTER" : "QUICK BUTTONS", 953, 393, 233, 52, MINT, true))
        a->input = !a->input;

    ui_text(a,"369 RULES",595,468,22,PLUM,false);
    if(ui_button(a,"BASIC",785,465,180,55,a->chosen==CLASSIC?CORAL:CREAM,true)) a->chosen=CLASSIC;
    if(ui_button(a,"ITEMS + EVENTS",980,465,210,55,a->chosen==ITEMS?MINT:CREAM,true)) a->chosen=ITEMS;

    if (ui_button(a, "START", 595, 560, 591, 56, CORAL, true))
        app_start(a);
}
