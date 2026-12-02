#include "scene_internal.h"
static const char *friends[]={"BUNNY","MISO","BIBI","BOMO","RUBY","PANDA","FROGGY","KOALA"};
const char *scene_friend_name(int index) {return friends[index>=0 && index<SKINS?index:0];}
bool scene_back_header(App *a,const char *title,Scene back) {
    if (!ui_header(a,title)) return false;
    back_request(a,back);return true;
}
void guide_toggle(App *a){
    if(a->scene==TITLE || a->leave_action)return;
    if(a->guide==GUIDE_CLOSED){
        a->guide_focus=a->focus;a->guide=GUIDE_RULES;a->focus=0;
    }else{
        a->guide=GUIDE_CLOSED;a->focus=a->guide_focus;
    }
    a->click=a->activate=a->moved=false;
}
void guide_turn(App *a,GuidePage page){
    if(a->guide==GUIDE_CLOSED || a->leave_action || page==a->guide)return;
    if(page!=GUIDE_RULES && page!=GUIDE_REWARDS)return;
    a->guide=page;a->focus=0;a->click=a->activate=a->moved=false;
}
void guide_frame(App *a,const char *title){
    SDL_SetRenderDrawColor(a->renderer,47,30,51,111);SDL_RenderFillRect(a->renderer,NULL);
    ui_round(a,133,115,1016,536,25,(SDL_Color){70,50,66,42});
    ui_round(a,132,108,1016,536,24,(SDL_Color){255,252,244,233});
    ui_round(a,176,137,58,34,14,LAVENDER);ui_text(a,"F1",205,142,16,PLUM,true);
    ui_text(a,title,640,126,34,PLUM,true);
    ui_text(a,a->guide==GUIDE_RULES?"1 / 2":"2 / 2",1066,139,19,MUTED,true);
    ui_round(a,175,185,930,2,1,(SDL_Color){198,179,192,120});
    a->button_count=0;
}
void guide_render(App *a){
    bool rules=a->guide==GUIDE_RULES;
    if(rules)guide_rules(a);else guide_rewards(a);
    if(ui_button(a,rules?SAY(a,"보상표  >","Rewards  >"):SAY(a,"<  설명","<  Instructions"),
                 rules?875:176,567,230,52,LAVENDER,true)){
        guide_turn(a,rules?GUIDE_REWARDS:GUIDE_RULES);return;
    }
    if(ui_button(a,SAY(a,"닫기","Close"),535,567,210,52,MINT,true))guide_toggle(a);
}
