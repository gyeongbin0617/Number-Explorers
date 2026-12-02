#include "app.h"
void app_update(App *a,double dt){
    if(a->guide!=GUIDE_CLOSED || a->leave_action)return;
    a->clock+=dt;
    if(a->scene==COUNT_STUDY)count_update(a,dt);
    if(a->scene==MATCH && !a->paused){
        Phase before=a->game.phase;game_update(&a->game,dt);
        if(before==TURN && a->game.phase==FEEDBACK){app_note_feedback(a);audio_cue(a,a->game.success?1:2);}
        if(a->game.phase==FINISHED)app_finish(a);
    }
}
typedef struct{bool click,activate,moved;int focus;} Inputs;
static Inputs hide_input(App *a){
    Inputs saved={a->click,a->activate,a->moved,a->focus};
    a->click=a->activate=a->moved=false;a->focus=-1;return saved;
}
static void restore(App *a,Inputs saved){a->click=saved.click;a->activate=saved.activate;a->moved=saved.moved;a->focus=saved.focus;}
void app_render(App *a){
    a->button_count=0;
    SDL_SetRenderDrawColor(a->renderer,250,240,222,255);SDL_RenderClear(a->renderer);
    ui_background(a,a->scene==TITLE?0:a->save.background,(SDL_Rect){0,0,WIDTH,HEIGHT});
    SDL_SetRenderDrawColor(a->renderer,255,249,239,a->scene==TITLE?115:a->scene==MATCH?170:a->save.background?155:222);
    SDL_RenderFillRect(a->renderer,NULL);
    if(a->scene!=TITLE){
        ui_round(a,18,12,1244,89,23,(SDL_Color){255,253,246,245});
        ui_round(a,38,99,1204,2,1,(SDL_Color){214,204,200,180});
    }
    bool was_leave=a->leave_action!=LEAVE_NONE,was_info=a->guide!=GUIDE_CLOSED;
    Inputs saved={0};if(was_leave || was_info)saved=hide_input(a);
    render_scene(a);
    if(a->scene!=TITLE && ui_button(a,"HELP [F1]",891,30,154,48,LAVENDER,true))guide_toggle(a);
    if(was_info && !was_leave)restore(a,saved);
    if(a->guide!=GUIDE_CLOSED)guide_render(a);
    if(was_leave)restore(a,saved);
    if(a->leave_action){a->button_count=0;leave_render(a);}
    if(!a->leave_action && a->guide==GUIDE_CLOSED && a->clock<a->toast_end){
        ui_round(a,270,651,740,45,18,PLUM);ui_text(a,a->toast,640,662,18,CREAM,true);
    }
    a->previous_buttons=a->button_count;
    if(a->focus>=a->button_count && a->leave_action)a->focus=0;
    a->click=a->activate=a->moved=false;
}
