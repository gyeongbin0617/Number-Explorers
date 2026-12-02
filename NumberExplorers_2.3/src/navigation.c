#include "app.h"
#include <stdio.h>

static bool live_round(const App *a){
    switch(a->scene){
    case MATCH: return a->game.phase!=FINISHED && !a->recorded;
    case TRAIN: return a->train.stage<TRAIN_STAGES;
    case LEARN: return a->lesson.kind==GAME_TABLES && a->lesson.index<LESSON_LENGTH;
    case HANOI_GAME: return a->tower_active;
    default: return false;
    }
}
static void leave_now(App *a,int action,Scene target){
    a->click=a->activate=a->moved=false;
    if(action==LEAVE_APP || action==LEAVE_SCREEN){
        if(a->scene==HANOI_GAME)a->tower_active=false; /* Entry was already paid. */
        if(action==LEAVE_APP)a->running=false;else app_go(a,target);
    }else if(action==LEAVE_BUY){a->buying=false;a->focus=0;}
    else if(action==LEAVE_SHEET){a->show_table=false;a->focus=0;if(a->sheet_from_hub){a->sheet_from_hub=false;app_go(a,STUDY_HUB);}}
}
void request_leave(App *a,int action,Scene target){
    if(a->leave_action){if(action==LEAVE_APP && a->leave_action!=LEAVE_APP){a->leave_action=action;a->focus=0;}return;}
    if((action!=LEAVE_SCREEN && action!=LEAVE_APP) || !live_round(a)){leave_now(a,action,target);return;}
    a->leave_focus=a->focus;a->leave_action=action;a->leave_target=target;a->focus=0;
    a->click=a->activate=a->moved=false;
}
void back_request(App *a,Scene target){request_leave(a,LEAVE_SCREEN,target);}
void leave_decide(App *a,bool yes){
    int action=a->leave_action;if(!action)return;
    a->leave_action=LEAVE_NONE;a->click=a->activate=a->moved=false;a->focus=a->leave_focus;
    if(yes)leave_now(a,action,a->leave_target);
}
void leave_render(App *a){
    bool quit=a->leave_action==LEAVE_APP;
    const char *body=SAY(a,"지금 나가면 이번 판은 여기서 끝나요.","Leaving ends this round here.");
    char detail[180];
    if(a->scene==HANOI_GAME){
        snprintf(detail,sizeof(detail),SAY(a,"지금 나가면 입장료 %d코인은 돌아오지 않아요.","Leaving spends the %d-coin entry fee and ends this round."),HANOI_ENTRY_FEE);
        body=detail;
    }
    SDL_SetRenderDrawColor(a->renderer,38,29,44,122);SDL_RenderFillRect(a->renderer,NULL);
    ui_panel(a,282,192,716,325,CREAM);
    ui_text(a,quit?SAY(a,"이번 판을 그만두고 종료할까요?","End this round and quit?"):SAY(a,"이번 판에서 나갈까요?","Leave this round?"),640,230,33,PLUM,true);
    ui_text(a,body,640,319,20,MUTED,true);
    if(ui_button(a,SAY(a,"계속하기","Keep playing"),336,414,283,59,MINT,true)){leave_decide(a,false);return;}
    if(ui_button(a,quit?SAY(a,"종료하기","Quit game"):SAY(a,"나가기","Leave"),657,414,283,59,CORAL,true))leave_decide(a,true);
}
