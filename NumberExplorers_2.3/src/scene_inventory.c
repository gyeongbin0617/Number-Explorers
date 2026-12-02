#include "scene_internal.h"
#include <stdio.h>
static const char *bg_name(App *a,int i){
    const char *ko[]={"포근한 방","봄 소풍","노을 바다","별이 뜬 밤","구름 기찻길","반딧불 정원"};
    const char *en[]={"Cozy room","Spring picnic","Sunset beach","Starry night","Cloud railway","Firefly garden"};
    return a->save.language?ko[i]:en[i];
}
static void equip(App *a,bool bg,int id){
    Save prev=a->save;
    if(!catalog_select(&a->save,bg,id))return;
    if(!save_write(a)){a->save=prev;app_message(a,"Could not save progress. Check folder access.");}
    else app_message(a,SAY(a,"적용했어요!","Equipped!"));
}
static void purchase(App *a,bool bg){
    int id=a->buy_id,price=catalog_price(bg,id);char b[120];
    if(ui_header(a,"INVENTORY")){request_leave(a,LEAVE_BUY,INVENTORY);return;}
    ui_panel(a,273,157,734,462,CREAM);
    ui_text(a,bg?bg_name(a,id):scene_friend_name(id),640,180,33,PLUM,true);
    if(bg)ui_background(a,id,(SDL_Rect){485,250,310,140});else ui_avatar(a,id,569,237,142,true,true);
    snprintf(b,sizeof(b),SAY(a,"%d코인에 구매하고 사용할까요?","Buy and equip for %d coins?"),price);
    ui_text(a,b,640,417,25,PLUM,true);
    snprintf(b,sizeof(b),SAY(a,"구매 후 잔액  %d코인","Balance: %d coins"),a->save.coins-price);ui_text(a,b,640,467,18,MUTED,true);
    if(ui_button(a,"CANCEL",335,539,273,53,CREAM,true)){a->buying=false;a->focus=0;}
    if(ui_button(a,SAY(a,"구매하고 사용","Buy & equip"),665,539,280,53,MINT,a->save.coins>=price)){equip(a,bg,id);a->buying=false;a->focus=0;}
}
void scene_inventory(App *a){
    bool bg=a->shop_category==1;
    if(a->buying){purchase(a,bg);return;}
    if(scene_back_header(a,"INVENTORY",LOBBY))return;
    if(ui_button(a,"CHARACTERS",318,117,306,49,!bg?CORAL:CREAM,true)){a->shop_category=0;a->shop_tab=0;return;}
    if(ui_button(a,"BACKGROUNDS",655,117,306,49,bg?MINT:CREAM,true)){a->shop_category=1;a->shop_tab=0;return;}
    int total=bg?BACKDROPS:SKINS,pages=(total+3)/4;
    if(a->shop_tab<0 || a->shop_tab>=pages)a->shop_tab=0;
    int count=total-a->shop_tab*4;if(count>4)count=4;
    for(int slot=0;slot<count;slot++){
        int id=slot+a->shop_tab*4,x=(WIDTH-count*302)/2+slot*302,price=catalog_price(bg,id),done=0,need=0;
        bool owned=bg?((a->save.bg_owned&(1<<id))!=0):catalog_unlocked(&a->save,id,&done,&need);
        bool selected=(bg?a->save.background:a->save.skin)==id;
        char label[128],buy[80];ui_panel(a,x,194,276,406,CREAM);
        if(bg)ui_background(a,id,(SDL_Rect){x+15,223,246,158});
        else{ui_round(a,x+43,208,192,192,96,id%2?MINT:LAVENDER);ui_avatar(a,id,x+43,209,192,selected,true);}
        ui_text(a,bg?bg_name(a,id):scene_friend_name(id),x+138,411,24,PLUM,true);
        if(owned)snprintf(label,sizeof(label),"%s",selected?SAY(a,"지금 사용 중","In use"):SAY(a,"보유 중","Owned"));
        else if(price>0 && !bg)snprintf(label,sizeof(label),SAY(a,"%d / %d회 또는 %d코인","%d / %d runs or %d coins"),done,need,price);
        else if(price>0)snprintf(label,sizeof(label),SAY(a,"가격  %d코인","Price: %d coins"),price);
        else{const char *mode=id==1||id==4?"369":id==2||id==5?SAY(a,"기차","Train"):id==3||id==6?SAY(a,"연산","Math"):SAY(a,"전체","All");
            snprintf(label,sizeof(label),"%s  %d / %d",mode,done,need);}
        ui_text(a,label,x+138,468,18,MUTED,true);
        if(selected)snprintf(buy,sizeof(buy),"%s",L(a,"EQUIPPED"));
        else if(owned)snprintf(buy,sizeof(buy),"%s",L(a,"EQUIP"));
        else if(price && a->save.coins<price)snprintf(buy,sizeof(buy),SAY(a,"%d코인 부족","Need %d coins"),price-a->save.coins);
        else snprintf(buy,sizeof(buy),"%s",price?SAY(a,"구매","Buy"):SAY(a,"판수로 해금","Play to unlock"));
        if(ui_button(a,buy,x+22,525,232,49,owned?MINT:CORAL,!selected && (owned || (price>0 && a->save.coins>=price)))){
            if(owned)equip(a,bg,id);else{a->buying=true;a->buy_id=id;a->focus=0;}return;
        }
    }
    char b[40];snprintf(b,sizeof(b),"%d / %d",a->shop_tab+1,pages);
    if(ui_button(a,"<",409,635,110,45,LAVENDER,a->shop_tab>0))a->shop_tab--;
    ui_text(a,b,640,640,21,PLUM,true);
    if(ui_button(a,">",761,635,110,45,MINT,a->shop_tab+1<pages))a->shop_tab++;
}
void scene_settings(App *a) {
    if (scene_back_header(a, "SETTINGS", a->settings_back))
        return;
    ui_panel(a, 220, 126, 840, 529, CREAM);
    if (a->reset_confirm) {
        ui_text(a, "Reset settings?", 640, 268, 34, PLUM, true);
        if (ui_button(a, "CANCEL", 340, 380, 600, 64, MINT, true))
            a->reset_confirm = false;
        if (ui_button(a, "RESET", 340, 468, 600, 58, CORAL, true)) {
            if (a->audio)
                SDL_LockAudioDevice(a->audio);
            Save before=a->save;
            app_reset_settings(&a->save);
            if (a->audio)
                SDL_UnlockAudioDevice(a->audio);
            SDL_SetWindowFullscreen(a->window, 0);
            if(!save_write(a)) {a->save=before;SDL_SetWindowFullscreen(a->window,a->save.fullscreen?SDL_WINDOW_FULLSCREEN_DESKTOP:0);app_message(a,"Could not save progress. Check folder access.");return;}
            a->reset_confirm = false;
            app_message(a, "Reset complete");
        }
        return;
    }
    for (int i = 0; i < 2; i++) {
        int y = 158 + i * 73;
        ui_text(a, i == 0 ? "Music" : "Sound effects", 260, y + 11, 23, PLUM, false);
        int *v = i == 0 ? &a->save.music : &a->save.sfx;
        if (ui_button(a, "-", 731, y, 56, 47, CREAM, true)) {
            if (a->audio)
                SDL_LockAudioDevice(a->audio);
            *v = *v >= 10 ? *v - 10 : 0;
            if (a->audio)
                SDL_UnlockAudioDevice(a->audio);
            save_write(a);
        }
        char value[30];
        snprintf(value, sizeof(value), "%d%%", *v);
        ui_text(a, value, 863, y + 10, 23, PLUM, true);
        if (ui_button(a, "+", 945, y, 56, 47, CREAM, true)) {
            if (a->audio)
                SDL_LockAudioDevice(a->audio);
            *v = *v <= 90 ? *v + 10 : 100;
            if (a->audio)
                SDL_UnlockAudioDevice(a->audio);
            save_write(a);
        }
    }
    ui_text(a, "Fullscreen", 260, 318, 23, PLUM, false);
    if (ui_button(a, a->save.fullscreen ? "ON  /  F11" : "OFF  /  F11", 731, 305, 270, 48, LAVENDER,
                  true)) {
        a->save.fullscreen = !a->save.fullscreen;
        SDL_SetWindowFullscreen(a->window, a->save.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
        save_write(a);
    }
    ui_text(a, "Motion", 260, 391, 23, PLUM, false);
    if (ui_button(a, a->save.motion ? "ON" : "REDUCED", 731, 378, 270, 48, MINT, true)) {
        a->save.motion = !a->save.motion;
        save_write(a);
    }
    ui_text(a, "Language / 언어", 260, 464, 23, PLUM, false);
    if (ui_button(a, a->save.language ? "한국어 >" : "English >", 731, 451, 270, 48, LAVENDER,
                  true)) {
        a->save.language = !a->save.language;
        if (!save_write(a))
            app_message(a, "Could not save progress. Check folder access.");
    }
    if (ui_button(a, "RESET SETTINGS", 260, 570, 334, 54, CREAM, true)) {
        a->reset_confirm = true;
        a->focus = 0;
    }
    if (ui_button(a, "DONE", 670, 570, 331, 54, CORAL, true)) {
        save_write(a);
        back_request(a, a->settings_back);
    }
}
