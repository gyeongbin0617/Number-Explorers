#include "app.h"
#include "number_range.h"
#include <stdio.h>
#include <time.h>
static const char *const symbol[]={"+","−","×","÷"};
static const char *name(App *a,int kind){return kind==GAME_TABLES?SAY(a,"구구단을 외우자","Times Table Jam"):SAY(a,"사칙연산 학습","Arithmetic practice");}
void learn_begin(App *a){
    learn_start(&a->lesson,a->learn_kind,a->learn_level,a->learn_operation,a->learn_table,(uint32_t)time(NULL)^(uint32_t)SDL_GetPerformanceCounter());
    app_go(a,LEARN);
}
void learn_choose(App *a,int choice){
    Learn *l=&a->lesson;
    if(a->scene!=LEARN || l->index>=LESSON_LENGTH || l->solved || choice<0 || choice>2)return;
    bool ok=learn_answer(l,choice);
    if(!ok){char b[20];snprintf(b,sizeof(b),"%d",l->choices[choice]);
        mistake_record(&a->save.mistakes,l->kind==GAME_TABLES?SRC_TIMES:SRC_STUDY,l->op+1,l->left,l->right,l->answer,b);
        if(!save_write(a))app_message(a,"Could not save progress. Check folder access.");
    }
    audio_cue(a,ok?3:2);
}
void learn_advance(App *a){
    Learn *l=&a->lesson;if(a->scene!=LEARN || !l->solved || l->index>=LESSON_LENGTH)return;
    if(++l->index<LESSON_LENGTH){learn_question(l);return;}
    if(!l->rewarded){l->rewarded=true;earn_run(a,l->kind==GAME_TABLES?REWARD_TABLES:RUN_STUDY,l->first_correct);
        if(!save_write(a))app_message(a,"Could not save progress. Check folder access.");
        audio_cue(a,3);
    }
}
static void close_sheet(App *a){
    request_leave(a,LEAVE_SHEET,LEARN_SETUP);
}
static void table_sheet(App *a){
    int t=a->learn_table?a->learn_table:2;char b[64];
    ui_panel(a,145,119,990,527,CREAM);
    snprintf(b,sizeof(b),SAY(a,"%d단을 읽어 봐요","Read the %d times table"),t);ui_text(a,b,640,149,33,PLUM,true);
    for(int k=2;k<=9;k++){snprintf(b,sizeof(b),SAY(a,"%d단","%d"),k);
        if(ui_button(a,b,226+(k-2)*105,205,94,36,k==t?CORAL:CREAM,true))a->learn_table=k;}
    for(int i=1;i<=9;i++){
        int x=216+((i-1)/3)*300,y=265+((i-1)%3)*72;
        ui_round(a,x,y,242,57,14,i%2?MINT:LAVENDER);
        snprintf(b,sizeof(b),"%d × %d = %d",t,i,t*i);ui_text(a,b,x+121,y+8,26,PLUM,true);
    }
    if(ui_button(a,"<",227,536,105,55,CREAM,true))a->learn_table=t==2?9:t-1;
    if(ui_button(a,">",948,536,105,55,CREAM,true))a->learn_table=t==9?2:t+1;
    if(ui_button(a,"DONE",410,536,460,56,CORAL,true))close_sheet(a);
}
static void setup(App *a){
    bool times=a->learn_kind==GAME_TABLES;char b[80];
    ui_panel(a,57,138,416,515,CREAM);ui_text(a,name(a,a->learn_kind),265,166,31,PLUM,true);
    ui_avatar(a,a->save.skin,167,241,197,true,true);
    ui_text(a,times?SAY(a,"한 단을 골라 리듬처럼!","Pick a table and find the beat!"):SAY(a,"그림을 보고 천천히!","Count the shapes at your pace!"),265,471,21,PLUM,true);
    ui_text(a,times?SAY(a,"한 단의 곱셈을 순서 없이 풀어요","Nine facts in a mixed order"):SAY(a,"시간 제한 없는 9문제","9 questions, no timer"),265,538,18,MUTED,true);
    ui_panel(a,504,138,718,515,CREAM);
    ui_text(a,times?SAY(a,"어느 단으로 놀까?","Choose a table"):SAY(a,"어떤 계산을 해 볼까?","Choose an operation"),552,166,29,PLUM,false);
    if(times){
        for(int i=0;i<9;i++){int v=i==0?0:i+1;
            if(v)snprintf(b,sizeof(b),SAY(a,"%d단","Table %d"),v);else snprintf(b,sizeof(b),"%s",SAY(a,"랜덤 단","Random"));
            if(ui_button(a,b,552+(i%5)*128,259+(i/5)*76,117,53,a->learn_table==v?CORAL:CREAM,true))a->learn_table=v;
        }
        if(ui_button(a,SAY(a,"구구단표 보기","Read the table"),552,448,622,53,LAVENDER,true)){a->show_table=true;return;}
    }else{
        const char *ko[]={"더하기","빼기","곱하기","나누기","섞어서"},*en[]={"Add","Subtract","Multiply","Divide","Mixed"};
        for(int i=0;i<5;i++)if(ui_button(a,a->save.language?ko[i]:en[i],551+i*127,262,118,54,a->learn_operation==i?MINT:CREAM,true))a->learn_operation=i;
        ui_text(a,SAY(a,"어디까지 셀까?","Number range"),554,384,23,PLUM,false);
        for(int i=0;i<3;i++){snprintf(b,sizeof(b),SAY(a,"%d 이하","Up to %d"),(int[]){10,50,NUMBER_MAX}[i]);
            if(ui_button(a,b,552+i*212,441,197,55,a->learn_level==i?LAVENDER:CREAM,true))a->learn_level=i;}
    }
    if(ui_button(a,"START",551,553,623,60,CORAL,true))learn_begin(a);
}
static void dot(App *a,int x,int y,int sz,SDL_Color color,bool crossed){
    ui_round(a,x,y,sz,sz,sz/2,(SDL_Color){32,27,32,255});
    ui_round(a,x+2,y+2,sz-4,sz-4,(sz-4)/2,color);
    if(crossed){SDL_SetRenderDrawColor(a->renderer,55,39,52,255);SDL_RenderDrawLine(a->renderer,x-1,y+sz,x+sz,y-1);}
}
static void pictures(App *a,Learn *l){
    if(l->op==OP_ADD || l->op==OP_SUB){
        int n=l->op==OP_ADD?l->answer:l->left,cols=n<10?(n?n:1):10,rows=(n+9)/10;
        int start=640-(cols-1)*20-13,y0=342-(rows-1)*15;
        for(int i=0;i<n;i++){bool cross=l->op==OP_SUB && i>=l->answer;
            int x=n>50?333+(i/50)*314+(i%10)*28:start+i%10*40;
            int y=n>50?284+((i%50)/10)*29:y0+i/10*30;
            dot(a,x,y,n>50?20:24,cross?LAVENDER:l->op==OP_ADD && i>=l->left?MINT:CORAL,cross);}
    }else{
        int groups=l->right,each=l->op==OP_MUL?l->left:l->answer;
        int cols=groups>5?5:groups,x0=640-cols*96/2,y0=groups>5?281:313;
        for(int i=0;i<groups;i++){int x=x0+i%5*96,y=y0+i/5*70;
            ui_round(a,x+3,y,88,66,12,(SDL_Color){239,230,215,255});
            int per=each>9?4:3;
            for(int j=0;j<each;j++)dot(a,x+10+j%per*(per==4?18:24),y+5+j/per*19,15,i%2?MINT:CORAL,false);
        }
    }
}
void learn_render(App *a){
    if(ui_header(a,a->show_table?SAY(a,"구구단표","Times tables chart"):name(a,a->learn_kind))){
        if(a->show_table)close_sheet(a);
        else back_request(a,a->scene==LEARN?LEARN_SETUP:a->learn_kind==GAME_TABLES?SINGLE:STUDY_HUB);
        return;
    }
    if(a->scene==LEARN_SETUP){if(a->show_table)table_sheet(a);else setup(a);return;}
    Learn *l=&a->lesson;char b[140];bool times=l->kind==GAME_TABLES;
    if(l->index>=LESSON_LENGTH){
        ui_panel(a,245,131,790,506,CREAM);ui_text(a,times?SAY(a,"구구단 한 판 완주!","Table complete!"):SAY(a,"연습 끝! 잘했어요","Practice complete!"),640,157,35,PLUM,true);
        ui_avatar(a,a->save.skin,551,225,178,true,true);
        snprintf(b,sizeof(b),SAY(a,"한 번에 맞힌 문제   %d / 9","Correct on first try   %d / 9"),l->first_correct);ui_text(a,b,640,424,24,PLUM,true);
        if(times)reward_label(a,b,sizeof(b));else snprintf(b,sizeof(b),"%s",SAY(a,"틀린 문제는 오답노트에서 볼 수 있어요","Your missed questions are in the notebook."));
        ui_text(a,b,640,479,21,MUTED,true);
        if(ui_button(a,"PLAY AGAIN",318,559,299,55,MINT,true)){learn_begin(a);return;}
        if(ui_button(a,"< BACK",662,559,300,55,LAVENDER,true))back_request(a,times?SINGLE:STUDY_HUB);
        return;
    }
    for(int i=0;i<9;i++)ui_round(a,454+i*44,120,30,14,7,i<l->index?MINT:i==l->index?CORAL:(SDL_Color){220,209,209,255});
    ui_panel(a,256,156,768,365,CREAM);ui_avatar(a,a->save.skin,50,264,163,true,true);ui_avatar(a,app_bot_skin(a,1),1065,264,163,l->solved,true);
    if(times)snprintf(b,sizeof(b),SAY(a,"%d단  ·  %d번째 박자","Table %d  /  Beat %d"),l->left,l->index+1);
    else snprintf(b,sizeof(b),SAY(a,"그림 계산  ·  %d / 9","Picture math  /  %d of 9"),l->index+1);
    ui_text(a,b,640,166,20,MUTED,true);
    if(l->solved)snprintf(b,sizeof(b),"%d %s %d = %d",l->left,symbol[l->op],l->right,l->answer);
    else snprintf(b,sizeof(b),"%d %s %d = ?",l->left,symbol[l->op],l->right);
    ui_text(a,b,640,203,43,PLUM,true);pictures(a,l);
    const char *h[]={"Count all the circles.","Count circles without a slash.","Count circles in all groups.","Count circles in one group."};
    if(l->solved)ui_text(a,"Correct!",640,451,24,PLUM,true);
    else if(l->attempts){snprintf(b,sizeof(b),"%s  %s",L(a,"Try again"),L(a,h[l->op]));ui_text(a,b,640,451,20,PLUM,true);}
    else ui_text(a,h[l->op],640,451,20,MUTED,true);
    if(l->solved){if(ui_button(a,l->index==8?"DONE":"NEXT",434,555,412,72,MINT,true))learn_advance(a);}
    else for(int i=0;i<3;i++){snprintf(b,sizeof(b),"%d",l->choices[i]);
        if(ui_button(a,b,313+i*232,548,190,79,i==0?CORAL:i==1?MINT:LAVENDER,true)){learn_choose(a,i);return;}}
    ui_text(a,SAY(a,"버튼을 누르거나 숫자 키 1 · 2 · 3","Click an answer, or use keys 1 / 2 / 3"),640,654,17,MUTED,true);
}
