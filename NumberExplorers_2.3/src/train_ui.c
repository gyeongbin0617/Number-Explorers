#include "app.h"
#include <stdio.h>
#include <time.h>

void train_begin(App *a) {
    train_start_level(&a->train,a->train_level,(unsigned)time(NULL) ^ (unsigned)SDL_GetTicks());
    app_go(a,TRAIN);
}
void train_answer(App *a, int choice) {
    if(a->scene!=TRAIN) return;
    int result=train_choose(&a->train,choice);
    if(result==0) {
        Train *t=&a->train;
        char given[20];snprintf(given,sizeof(given),"%d",t->options[choice]);
        mistake_record(&a->save.mistakes,SRC_TRAIN,train_note_kind(t),t->start,train_note_rule(t),t->answer,given);
        if(!save_write(a)) app_message(a,"Could not save progress. Check folder access.");
        audio_cue(a,2);
    } else if(result>=1) audio_cue(a,3);
}
void train_advance(App *a) {
    if(a->scene!=TRAIN || !a->train.solved || a->train.stage>=TRAIN_STAGES) return;
    train_next(&a->train);
    if(a->train.stage==TRAIN_STAGES && !a->train.rewarded) {
        a->train.rewarded=1;
        earn_run(a,REWARD_TRAIN,a->train.clean_stations);
        if(!save_write(a)) app_message(a,"Could not save progress. Check folder access.");
        audio_cue(a,3);
    }
}
static void rail(App *a,int x,int y) {
    ui_round(a,x,y,126,16,7,PLUM);
    for(int i=0;i<4;i++) ui_round(a,x+10+i*34,y-14,8,43,3,MUTED);
}
void train_render(App *a) {
    if(ui_header(a,"NUMBER TRAIN")) {back_request(a,SINGLE);return;}
    Train *t=&a->train;
    ui_panel(a,48,128,1184,524,CREAM);
    if(t->stage==TRAIN_STAGES) {
        ui_text(a,a->save.language?"종착역 도착!":"Destination reached!",640,170,42,PLUM,true);
        ui_avatar(a,a->save.skin,515,256,245,true,true);
        char stats[96];snprintf(stats,sizeof(stats),SAY(a,"한 번에 맞힌 역   %d / 10","Stations correct on first try   %d / 10"),t->clean_stations);ui_text(a,stats,640,496,25,MUTED,true);
        char gain[120];reward_label(a,gain,sizeof(gain));ui_text(a,gain,640,540,24,PLUM,true);
        if(ui_button(a,"PLAY AGAIN",300,588,310,52,MINT,true)) train_begin(a);
        if(ui_button(a,"< BACK",670,588,310,52,LAVENDER,true)) back_request(a,SINGLE);
        return;
    }
    char b[128];
    snprintf(b,sizeof(b),a->save.language?"숫자 기차 · %d / %d역":"NUMBER TRAIN · STATION %d / %d",t->stage+1,TRAIN_STAGES);
    ui_text(a,b,640,155,27,PLUM,true);
    ui_text(a,a->save.language?"? 레일을 차례대로 채워 기차를 움직여요":"Fill the missing rails to move the train",640,211,23,MUTED,true);
    for(int i=0;i<6;i++) {
        int x=103+i*179;
        rail(a,x,399);
        bool hidden=false;
        for(int j=t->filled;j<t->blank_count;j++) if(t->blank[j]==i && !t->solved) hidden=true;
        bool active=hidden && i==t->blank[t->filled];
        if(active)ui_round(a,x-15,283,156,112,30,PLUM);
        ui_round(a,x-12,286,150,106,28,hidden?(active?LAVENDER:CREAM):(i%2?MINT:CORAL));
        if(!hidden) {
            snprintf(b,sizeof(b),"%d",t->values[i]);
            ui_text(a,b,x+63,305,42,PLUM,true);
        } else ui_text(a,"?",x+63,305,45,PLUM,true);
        if(i<5 && (t->attempts || t->level==0) &&
           (t->solved || (i!=t->blank[t->filled] && i+1!=t->blank[t->filled]))) {
            int diff=t->values[i+1]-t->values[i];
            snprintf(b,sizeof(b),"%+d",diff);
            ui_text(a,b,x+153,335,18,MUTED,true);
        }
    }
    if(t->solved || !t->attempts){
    int engine_x=74+(t->solved?5:t->stage%5)*179;
    ui_round(a,engine_x,451,142,49,19,CORAL);
    ui_round(a,engine_x+18,427,77,31,10,MINT);
    ui_round(a,engine_x+10,492,28,28,14,PLUM);
    ui_round(a,engine_x+102,492,28,28,14,PLUM);
    }
    if(t->solved) {
        ui_text(a,a->save.language?"정답! 기차가 출발해요":"Great! The train moves on",640,545,24,PLUM,true);
        if(ui_button(a,"NEXT STATION",460,581,360,59,MINT,true)) train_advance(a);
    } else {
        if(t->attempts) {
            train_hint_text(train_note_rule(t),a->save.language,b,sizeof(b));
            ui_round(a,199,433,882,63,19,LAVENDER);
            ui_text(a,b,640,448,22,PLUM,true);
        }
        for(int i=0;i<3;i++) {
            snprintf(b,sizeof(b),"%d",t->options[i]);
            if(ui_button(a,b,244+i*280,534,232,75,i==0?CORAL:i==1?MINT:LAVENDER,true)) {
                train_answer(a,i);return;
            }
        }
        ui_text(a,a->save.language?"레일을 누르거나 1·2·3을 눌러요":"Tap a rail or press 1 / 2 / 3",640,621,17,MUTED,true);
    }
}
