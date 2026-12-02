#include "app.h"

/* Pay once on admission. A successful move settles the round exactly once. */
bool tower_start(App *a){
    const HanoiPreset *p=hanoi_preset(a->tower_level);
    if(a->scene!=HANOI_SETUP || a->tower_active || !p || a->save.coins<HANOI_ENTRY_FEE)return false;
    a->save.coins-=HANOI_ENTRY_FEE;
    if(!save_write(a)){
        a->save.coins+=HANOI_ENTRY_FEE;app_message(a,"Could not save progress. Check folder access.");return false;
    }
    hanoi_start_ex(&a->tower,p->disks,p->rods);
    a->tower_limit=p->optimal_only?hanoi_minimum(p->disks,p->rods):0;
    a->tower_result=0;a->tower_payout=0;a->tower_active=true;
    app_go(a,HANOI_GAME);return true;
}
bool tower_move(App *a,int from,int to){
    if(a->scene!=HANOI_GAME || !a->tower_active)return false;
    const HanoiPreset *p=hanoi_preset(a->tower_level);if(!p)return false;
    Hanoi before=a->tower;
    if(!hanoi_move(&a->tower,from,to))return false;
    bool won=a->tower.done;
    if(!won && (!a->tower_limit || a->tower.moves<a->tower_limit)){audio_cue(a,0);return true;}
    int old_runs=a->save.hanoi_plays,amount=won?p->payout:0;
    if(amount>COIN_CAP-a->save.coins)amount=COIN_CAP-a->save.coins;
    a->save.coins+=amount;
    if(a->save.hanoi_plays<999999)a->save.hanoi_plays++;
    if(!save_write(a)){
        a->save.coins-=amount;a->save.hanoi_plays=old_runs;a->tower=before;
        app_message(a,"Could not save progress. Check folder access.");return false;
    }
    a->tower_active=false;a->tower_result=won?1:-1;a->tower_payout=amount;
    audio_cue(a,won?3:2);return true;
}
