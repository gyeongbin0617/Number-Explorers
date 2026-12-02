#include "app.h"
#include "number_range.h"
#include <stdio.h>
void count_korean(int n,char *out,size_t cap){
    if(!cap)return;
    if(n<=0 || n>=COUNT_MAX){snprintf(out,cap,"%s",n<=0?"영":"만");return;}
    const char *digits[]={"","일","이","삼","사","오","육","칠","팔","구"},*units[]={"천","백","십",""};
    char word[80]="";size_t used=0;
    const int values[]={1000,100,10,1};
    for(int k=0;k<4;k++){
        int digit=(n/values[k])%10;if(!digit)continue;
        used+=(size_t)snprintf(word+used,sizeof(word)-used,"%s%s",digit==1 && k<3?"":digits[digit],units[k]);
    }
    snprintf(out,cap,"%s",word);
}
void count_step(App *a,int dir){
    if(dir<0){if(a->counting)a->counting--;}
    else if(a->counting<COUNT_MAX)a->counting++;
    a->count_elapsed=0;
    if(a->counting>=COUNT_MAX)a->count_auto=false;
}
void count_update(App *a,double dt){
    if(!a->count_auto)return;
    a->count_elapsed+=dt;if(a->count_elapsed>=1.6)count_step(a,1);
}
static void number_card(App *a,int n,int x,int y,int w,int h,SDL_Color color,int large){
    char s[16];snprintf(s,sizeof(s),"%d",n);int font=large?72:39;
    ui_round(a,x,y,w,h,20,color);ui_text(a,s,x+w/2,y+(h-(int)(font*1.4))/2,font,PLUM,true);
}
static void counting(App *a){
    if(ui_header(a,SAY(a,"숫자 넘기기","Counting trail"))){back_request(a,STUDY_HUB);return;}
    ui_panel(a,96,132,1088,517,CREAM);
    ui_text(a,SAY(a,"한 칸 앞으로 가면 1만큼 커져요","One step forward adds one"),640,157,30,PLUM,true);
    const int jumps[]={1,100,1000,9990};
    ui_text(a,SAY(a,"바로 가기","Jump to"),397,201,16,MUTED,true);
    for(int i=0;i<4;i++){
        if(ui_button(a,(const char*[]){"1","100","1,000","9,990"}[i],450+i*104,196,96,32,CREAM,true)){
            a->counting=jumps[i];a->count_auto=false;a->count_elapsed=0;
        }
    }
    if(a->counting>0)number_card(a,a->counting-1,232,267,201,91,LAVENDER,0);
    if(a->counting>0)ui_text(a,"→",468,283,35,MUTED,true);
    number_card(a,a->counting,500,234,280,145,CORAL,1);
    if(a->counting<COUNT_MAX){ui_text(a,"→",811,283,35,MUTED,true);
        number_card(a,a->counting+1,844,267,201,91,MINT,0);}
    else ui_text(a,SAY(a,"만까지 도착!","Reached 10,000!"),944,291,23,PLUM,true);
    if(a->counting<=20){
        int n=(int)a->counting;
        for(int i=0;i<20;i++){int x=448+(i%10)*39,y=413+(i/10)*38;
            ui_round(a,x,y,27,27,13,PLUM);ui_round(a,x+2,y+2,23,23,11,i<n?(i<10?CORAL:MINT):CREAM);}
    }else{
        char b[110];snprintf(b,sizeof(b),SAY(a,"%d에 1을 더하면  %d","%d plus one makes  %d"),a->counting-1,a->counting);
        ui_text(a,b,640,426,25,PLUM,true);
    }
    if(ui_button(a,SAY(a,"이전 수","Previous"),197,524,258,63,LAVENDER,a->counting>0)){a->count_auto=false;count_step(a,-1);}
    if(ui_button(a,a->counting>=COUNT_MAX?SAY(a,"1부터 다시","Start again"):a->count_auto?SAY(a,"멈추기","Pause"):SAY(a,"자동 넘김","Auto play"),476,524,328,63,CREAM,true)){
        if(a->counting>=COUNT_MAX){a->counting=1;a->count_auto=false;}else a->count_auto=!a->count_auto;
        a->count_elapsed=0;}
    if(ui_button(a,SAY(a,"다음 수","Next number"),825,524,258,63,MINT,a->counting<COUNT_MAX)){a->count_auto=false;count_step(a,1);}
    if(a->save.language){char word[80];count_korean(a->counting,word,sizeof(word));ui_text(a,word,640,378,19,PLUM,true);}
    ui_text(a,SAY(a,"키보드 ← 이전  ·  → 다음","Keyboard: left for previous, right for next"),640,606,17,MUTED,true);
}
void study_render(App *a){
    if(a->scene==COUNT_STUDY){counting(a);return;}
    if(ui_header(a,SAY(a,"학습","Learning"))){back_request(a,LOBBY);return;}
    ui_text(a,SAY(a,"천천히 배워요","Learn at your own pace"),640,124,32,PLUM,true);
    for(int i=0;i<2;i++){
        int x=95+i*569;SDL_Color c=i?MINT:LAVENDER;
        ui_panel(a,x,197,520,406,CREAM);
        ui_text(a,i?SAY(a,"사칙연산 연습","Arithmetic practice"):SAY(a,"숫자 넘기기","Counting trail"),x+260,223,34,PLUM,true);
        ui_round(a,x+41,303,438,100,20,c);
        ui_text(a,i?"+   −   ×   ÷":"8    9    10    11",x+260,322,39,PLUM,true);
        ui_text(a,i?SAY(a,"100 이하의 수로 그림을 보며 풀어요","Use pictures and numbers up to 100"):SAY(a,"박수 없이 0부터 만까지 넘겨요","Count from 0 to 10,000, without clapping"),x+260,443,20,MUTED,true);
        if(ui_button(a,SAY(a,"배우기","Explore"),x+61,504,398,60,c,true)){
            if(i){a->learn_kind=LESSON_ARITHMETIC;a->show_table=false;app_go(a,LEARN_SETUP);}
            else app_go(a,COUNT_STUDY);
            return;
        }
    }
    if(ui_button(a,SAY(a,"구구단표 읽기  ·  2단~9단","Read the times tables  /  2 to 9"),440,630,400,51,CREAM,true)){
        a->learn_kind=LESSON_ARITHMETIC;a->sheet_from_hub=true;a->show_table=true;app_go(a,LEARN_SETUP);}
}
