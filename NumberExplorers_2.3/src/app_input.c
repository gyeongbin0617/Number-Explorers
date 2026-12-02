#include "app.h"
static void escape_scene(App *a){
    switch(a->scene){
    case TITLE:request_leave(a,LEAVE_APP,TITLE);break;
    case LOBBY:back_request(a,TITLE);break;
    case MATCH:case RESULT:case SETUP:case TUTORIAL:case TRAIN:case EXTRA_GAMES:back_request(a,SINGLE);break;
    case HANOI_GAME:back_request(a,HANOI_SETUP);break;
    case HANOI_SETUP:back_request(a,EXTRA_GAMES);break;
    case INVENTORY:if(a->buying)request_leave(a,LEAVE_BUY,INVENTORY);else back_request(a,LOBBY);break;
    case LEARN_SETUP:if(a->show_table)request_leave(a,LEAVE_SHEET,LEARN_SETUP);else back_request(a,a->learn_kind==GAME_TABLES?SINGLE:STUDY_HUB);break;
    case COUNT_STUDY:back_request(a,STUDY_HUB);break;
    case LEARN:back_request(a,LEARN_SETUP);break;
    case SETTINGS:back_request(a,a->settings_back);break;
    case STUDY_HUB:case SINGLE:case REVIEW:back_request(a,LOBBY);break;
    }
}
void app_event(App *a,SDL_Event *e){
    if(e->type==SDL_QUIT || (e->type==SDL_WINDOWEVENT && e->window.event==SDL_WINDOWEVENT_CLOSE)){
        request_leave(a,LEAVE_APP,TITLE);return;
    }
    if(e->type==SDL_WINDOWEVENT && e->window.event==SDL_WINDOWEVENT_FOCUS_LOST && a->scene==MATCH &&
       !a->leave_action && a->guide==GUIDE_CLOSED)a->paused=true;
    if(e->type==SDL_MOUSEMOTION){a->mx=e->motion.x;a->my=e->motion.y;a->moved=true;}
    if(e->type==SDL_MOUSEBUTTONUP && e->button.button==SDL_BUTTON_LEFT){
        a->mx=e->button.x;a->my=e->button.y;a->click=true;
        if(a->scene==TITLE && !a->leave_action)app_go(a,LOBBY);
    }
    if(e->type!=SDL_KEYDOWN || e->key.repeat)return;
    SDL_Keycode k=e->key.keysym.sym;
    if(a->leave_action){
        if(k==SDLK_ESCAPE)leave_decide(a,false);
        else if(k==SDLK_TAB || k==SDLK_LEFT || k==SDLK_RIGHT || k==SDLK_UP || k==SDLK_DOWN)a->focus=!a->focus;
        else if(k==SDLK_RETURN || k==SDLK_KP_ENTER || k==SDLK_SPACE)leave_decide(a,a->focus==1);
        return;
    }
    if(k==SDLK_F11){a->save.fullscreen=!a->save.fullscreen;SDL_SetWindowFullscreen(a->window,a->save.fullscreen?SDL_WINDOW_FULLSCREEN_DESKTOP:0);save_write(a);return;}
    if(k==SDLK_F1){guide_toggle(a);return;}
    if(a->guide!=GUIDE_CLOSED){
        if(k==SDLK_ESCAPE)guide_toggle(a);
        else if(k==SDLK_RIGHT)guide_turn(a,GUIDE_REWARDS);
        else if(k==SDLK_LEFT)guide_turn(a,GUIDE_RULES);
        else if(k==SDLK_TAB || k==SDLK_DOWN || k==SDLK_UP)a->focus=(a->focus==0)?1:0;
        else if(k==SDLK_RETURN || k==SDLK_KP_ENTER || k==SDLK_SPACE)a->activate=true;
        return;
    }
    if(k==SDLK_ESCAPE){escape_scene(a);return;}
    if(a->scene==TITLE){
        /* Unassigned function keys are not start input. */
        if(k<SDLK_F1 || k>SDLK_F12)app_go(a,LOBBY);
        return;
    }
    if(a->scene==HANOI_GAME && ((k>=SDLK_1 && k<=SDLK_5) || k==SDLK_h || k==SDLK_u)){tower_key(a,k);return;}
    if (a->scene == LEARN) {
        if (k >= SDLK_1 && k <= SDLK_3) {
            learn_choose(a, (int)(k - SDLK_1));
            return;
        }
        if ((k == SDLK_RETURN || k == SDLK_SPACE) && a->lesson.solved && a->lesson.index<LESSON_LENGTH) {
            learn_advance(a);
            return;
        }
    }
    if(a->scene==COUNT_STUDY && (k==SDLK_LEFT || k==SDLK_RIGHT)){
        a->count_auto=false;count_step(a,k==SDLK_LEFT?-1:1);return;
    }
    if (a->scene == TRAIN) {
        if (k>=SDLK_1 && k<=SDLK_3) {train_answer(a,(int)(k-SDLK_1));return;}
        if (a->train.stage<TRAIN_STAGES && a->train.solved && (k==SDLK_RETURN || k==SDLK_SPACE)) {
            train_advance(a);return;
        }
    }
    if (a->scene == MATCH && !a->paused) {
        app_game_key(a, k);
        return;
    }
    if (k == SDLK_TAB || k == SDLK_DOWN || k == SDLK_RIGHT) {
        if (a->previous_buttons)
            a->focus = (a->focus + 1) % a->previous_buttons;
    }
    if (k == SDLK_UP || k == SDLK_LEFT) {
        if (a->previous_buttons)
            a->focus = (a->focus + a->previous_buttons - 1) % a->previous_buttons;
    }
    if (k == SDLK_RETURN || k == SDLK_KP_ENTER || k == SDLK_SPACE)
        a->activate = true;
}
