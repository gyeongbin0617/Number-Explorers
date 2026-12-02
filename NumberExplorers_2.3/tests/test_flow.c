#include "app.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void click(App *a,int x,int y){SDL_Event e={0};e.type=SDL_MOUSEBUTTONUP;e.button.button=SDL_BUTTON_LEFT;e.button.x=x;e.button.y=y;app_event(a,&e);app_render(a);}
static void key(App *a,SDL_Keycode k){SDL_Event e={0};e.type=SDL_KEYDOWN;e.key.keysym.sym=k;app_event(a,&e);app_render(a);}
static void open_rewards(App *a){
    assert(a->guide==GUIDE_CLOSED);key(a,SDLK_F1);assert(a->guide==GUIDE_RULES);
    click(a,990,594);assert(a->guide==GUIDE_REWARDS);
}
static void snap(App *a,const char *name){
    const char *dir=getenv("NE_SNAPSHOTS");if(!dir)return;
    app_render(a);SDL_Surface *s=SDL_CreateRGBSurfaceWithFormat(0,WIDTH,HEIGHT,32,SDL_PIXELFORMAT_ARGB8888);assert(s);
    assert(SDL_RenderReadPixels(a->renderer,NULL,s->format->format,s->pixels,s->pitch)==0);
    char path[1100];snprintf(path,sizeof(path),"%s/%s.png",dir,name);assert(IMG_SavePNG(s,path)==0);SDL_FreeSurface(s);
}
static int answer(const int *o,int value){for(int i=0;i<3;i++)if(o[i]==value)return i;assert(0);return -1;}
static void confirm(App *a){assert(a->leave_action);click(a,802,441);assert(!a->leave_action);}
static void back(App *a,Scene target){key(a,SDLK_ESCAPE);assert(a->scene==target && !a->leave_action);}
static void quit_round(App *a,Scene target){
    Scene game=a->scene;key(a,SDLK_ESCAPE);assert(a->scene==game && a->leave_action==LEAVE_SCREEN);
    confirm(a);assert(a->scene==target);
}
static void close_event(App *a){SDL_Event e={0};e.type=SDL_QUIT;app_event(a,&e);app_render(a);}
static void counting(App *a){
    char word[80];const int values[]={0,10,100,101,1009,9999,10000};const char *names[]={"영","십","백","백일","천구","구천구백구십구","만"};
    for(int i=0;i<7;i++){count_korean(values[i],word,sizeof(word));assert(!strcmp(word,names[i]));}
    app_go(a,TITLE);key(a,SDLK_F2);assert(a->scene==TITLE && a->guide==GUIDE_CLOSED);
    snap(a,"title");key(a,SDLK_SPACE);assert(a->scene==LOBBY);snap(a,"home");
    click(a,630,368);assert(a->scene==STUDY_HUB);click(a,329,534);assert(a->scene==COUNT_STUDY);
    for(int i=1;i<99;i++)count_step(a,1);
    click(a,603,552);app_update(a,1.7);assert(a->counting==100 && a->count_auto);
    open_rewards(a);app_update(a,11);key(a,SDLK_RIGHT);assert(a->guide==GUIDE_REWARDS && a->counting==100 && a->count_auto);
    click(a,992,551);assert(a->guide==GUIDE_REWARDS && a->counting==100);
    key(a,SDLK_ESCAPE);app_update(a,1.7);assert(a->counting==101);
    click(a,80,52);assert(!a->leave_action && a->scene==STUDY_HUB);app_update(a,3);assert(a->counting==101);click(a,329,534);assert(a->scene==COUNT_STUDY);
    click(a,812,210);assert(a->counting==9990 && !a->count_auto);
    for(int i=0;i<9;i++)key(a,SDLK_RIGHT);
    click(a,601,552);app_update(a,2);assert(a->counting==10000 && !a->count_auto);
    key(a,SDLK_RIGHT);assert(a->counting==10000);snap(a,"count10000");
    click(a,600,552);key(a,SDLK_LEFT);key(a,SDLK_LEFT);assert(a->counting==0);
    back(a,STUDY_HUB);click(a,636,654);assert(a->show_table);click(a,1001,221);assert(a->learn_table==9);
    back(a,STUDY_HUB);assert(!a->show_table);
    puts("PASS: counting 0-10,000, Korean number names, modal freeze/resume, sheet navigation, 9 times table");
}
static void lessons(App *a){
    click(a,890,530);assert(a->scene==LEARN_SETUP && a->learn_kind==LESSON_ARITHMETIC);
    click(a,860,291);assert(a->learn_operation==OP_MUL);click(a,1080,465);assert(a->learn_level==2);
    click(a,852,575);assert(a->scene==LEARN);back(a,LEARN_SETUP);click(a,852,575);assert(a->scene==LEARN);int before=a->save.coins;
    for(int j=0;j<9;j++){int c=answer(a->lesson.choices,a->lesson.answer);if(!j)learn_choose(a,(c+1)%3);learn_choose(a,c);learn_advance(a);}
    learn_advance(a);assert(a->save.math_plays==1 && !a->save.times_plays && a->save.coins==before);
    assert(mistake_count(&a->save.mistakes,BOOK_MATH)==1);app_go(a,LOBBY);
    click(a,640,266);assert(a->scene==SINGLE);snap(a,"games");click(a,620,559);assert(a->learn_kind==GAME_TABLES);
    click(a,845,580);assert(a->scene==LEARN);click(a,85,57);assert(a->leave_action==LEAVE_SCREEN);key(a,SDLK_ESCAPE);assert(a->scene==LEARN && !a->leave_action);snap(a,"times");
    for(int j=0;j<9;j++){int c=answer(a->lesson.choices,a->lesson.answer);if(!j)learn_choose(a,(c+1)%3);learn_choose(a,c);learn_advance(a);}
    learn_advance(a);assert(a->save.times_plays==1 && a->recent_reward>=350 && a->recent_reward<=500 && a->save.coins==before+a->recent_reward);
    assert(mistake_count(&a->save.mistakes,BOOK_TIMES)==1);
    before=a->save.coins;click(a,807,582);assert(a->scene==SINGLE && !a->leave_action);click(a,1035,563);assert(a->scene==TRAIN);
    quit_round(a,SINGLE);assert(a->save.coins==before && !a->save.train_plays);
    a->train_level=2;click(a,1035,563);assert(a->scene==TRAIN);snap(a,"train");
    for(int j=0;j<10;j++){while(!a->train.solved){int c=answer(a->train.options,a->train.answer);
        if(j<4 && !a->train.filled)train_answer(a,(c+1)%3);
        train_answer(a,c);}train_advance(a);}
    train_advance(a);assert(a->save.train_plays==1 && a->train.clean_stations==6 && a->recent_reward>=200 && a->recent_reward<=350 && a->save.coins==before+a->recent_reward && mistake_count(&a->save.mistakes,BOOK_TRAIN)>0);
    back(a,SINGLE);
    puts("PASS: actual game completion, first-try payouts credited only once; early exits and learning earn no coins");
}
static void matches(App *a){
    app_go(a,SINGLE);click(a,228,558);assert(a->scene==TUTORIAL);
    click(a,612,565);assert(a->scene==SETUP);click(a,1095,488);assert(a->chosen==ITEMS);
    click(a,812,590);assert(a->scene==MATCH);Game *g=&a->game;app_update(a,2.6);assert(g->phase==TURN);
    double now=g->now;int before=a->save.coins,history=a->save.mistakes.count;
    key(a,SDLK_F2);assert(a->guide==GUIDE_CLOSED);
    click(a,970,54);assert(a->guide==GUIDE_RULES);snap(a,"guide369");
    key(a,SDLK_F2);assert(a->guide==GUIDE_RULES);
    click(a,990,594);assert(a->guide==GUIDE_REWARDS);key(a,SDLK_F2);assert(a->guide==GUIDE_REWARDS);snap(a,"rewards369");
    app_update(a,120);key(a,SDLK_c);click(a,510,552);
    assert(a->guide==GUIDE_REWARDS && !g->claps && a->save.mistakes.count==history && g->now==now && a->save.coins==before);
    close_event(a);assert(a->leave_action==LEAVE_APP && a->guide==GUIDE_REWARDS && a->running);
    app_update(a,40);key(a,SDLK_ESCAPE);assert(!a->leave_action && a->guide==GUIDE_REWARDS);
    click(a,291,594);assert(a->guide==GUIDE_RULES);
    key(a,SDLK_RIGHT);assert(a->guide==GUIDE_REWARDS);key(a,SDLK_LEFT);assert(a->guide==GUIDE_RULES);
    key(a,SDLK_RETURN);assert(a->guide==GUIDE_REWARDS);key(a,SDLK_TAB);key(a,SDLK_RETURN);assert(a->guide==GUIDE_CLOSED);
    key(a,SDLK_F1);assert(a->guide==GUIDE_RULES);key(a,SDLK_RIGHT);click(a,640,594);assert(a->guide==GUIDE_CLOSED && g->now==now);
    app_update(a,.2);assert(g->now>now && g->phase==TURN);
    key(a,SDLK_ESCAPE);assert(a->leave_action);now=g->now;app_update(a,15);assert(g->now==now);
    key(a,SDLK_RETURN);assert(!a->leave_action && a->scene==MATCH && !a->paused);
    g->value=33;g->current=0;app_game_key(a,SDLK_SPACE);
    const MistakeNote *n=mistake_at(&a->save.mistakes,BOOK_CLAP,0);
    assert(n && n->answer==2 && n->source==SRC_ITEMS && !strcmp(n->given,"n"));
    g->phase=TURN;g->value=99;g->current=0;g->deadline=g->now+.1;app_update(a,1.);
    n=mistake_at(&a->save.mistakes,BOOK_CLAP,0);assert(n && !strcmp(n->given,"t"));
    g->phase=TURN;g->value=10000;g->current=0;g->p[0].hp=1;app_game_key(a,SDLK_SPACE);app_update(a,2.);
    assert(a->scene==RESULT && a->save.played==1 && a->recent_reward>=100 && a->recent_reward<=500 && a->save.coins==before+a->recent_reward);
    before=a->save.coins;app_finish(a);open_rewards(a);key(a,SDLK_F1);assert(a->guide==GUIDE_CLOSED && a->save.coins==before && a->save.played==1);snap(a,"result");back(a,SINGLE);
    app_go(a,SETUP);for(int i=0;i<3;i++)click(a,267,488);assert(a->match_start==9991);
    click(a,812,590);assert(a->game.value==9991);g->phase=FINISHED;app_finish(a);assert(!a->recent_reward && a->save.coins==before && a->save.played==1);
    a->match_start=1;
    app_go(a,LOBBY);click(a,626,475);assert(a->scene==REVIEW);int count=mistake_count(&a->save.mistakes,BOOK_CLAP);
    click(a,1080,256);assert(mistake_count(&a->save.mistakes,BOOK_CLAP)==count-1);
    mistake_record(&a->save.mistakes,SRC_ITEMS,0,99,0,2,"t");assert(mistake_count(&a->save.mistakes,BOOK_CLAP)==count);
    snap(a,"notebook");click(a,750,147);assert(a->review_group==BOOK_TRAIN);
    puts("PASS: F1 instructions -> footer arrow -> rewards -> previous; keyboard/accessibility, inactive F2, timer pause, exit cancellation, round end and notebook");
}
static void inventory(App *a){
    app_go(a,LOBBY);click(a,215,608);assert(a->scene==INVENTORY);a->save.coins=6000;
    click(a,790,139);click(a,505,548);assert(a->buying);click(a,435,558);assert(!a->buying && a->save.coins==6000);
    click(a,505,548);click(a,805,558);assert(a->save.background==1 && a->save.coins==3000);
    assert(catalog_select(&a->save,true,0));assert(catalog_select(&a->save,true,1) && a->save.coins==3000);
    for(int i=1;i<BACKDROPS;i++)assert(catalog_price(true,i)==3000);
    click(a,508,139);click(a,808,654);assert(a->shop_tab==1);click(a,454,550);assert(a->buying);
    click(a,807,558);assert(a->save.skin==5 && a->save.coins==1500);
    assert(catalog_select(&a->save,false,5) && a->save.coins==1500);assert(!catalog_select(&a->save,false,8));
    assert(catalog_select(&a->save,false,6) && !a->save.coins && !catalog_select(&a->save,true,2));
    Save fresh={.owned=1,.coins=100,.train_plays=6};assert(catalog_select(&fresh,false,5) && fresh.coins==100);
    int owned=a->save.owned,notes=a->save.mistakes.count;app_reset_settings(&a->save);
    assert(a->save.owned==owned && a->save.skin==6 && a->save.mistakes.count==notes && !a->save.coins);
    puts("PASS: all backgrounds cost 3,000; two original friends optionally cost 1,500; free play unlocks and re-equipping");
}
static void solve_board(App *a){
    while(a->tower_active){
        int from,to;assert(hanoi_hint(&a->tower,&from,&to));
        key(a,(SDL_Keycode)(SDLK_1+from));key(a,(SDL_Keycode)(SDLK_1+to));
    }
}
static void tower(App *a){
    app_update(a,3.1);app_go(a,SINGLE);click(a,690,656);assert(a->scene==EXTRA_GAMES);snap(a,"more");
    click(a,640,566);click(a,1046,566);assert(a->scene==EXTRA_GAMES && !a->leave_action);
    key(a,SDLK_TAB);key(a,SDLK_TAB);key(a,SDLK_RETURN);assert(a->scene==SINGLE);
    click(a,690,656);click(a,234,569);assert(a->scene==HANOI_SETUP && a->tower_level==HANOI_EASY);
    a->save.coins=50;click(a,972,598);assert(a->scene==HANOI_SETUP && !tower_start(a) && a->save.coins==50);
    a->save.coins=100;snap(a,"hanoi_levels");
    const int rods[]={3,4,5},disks[]={3,5,7},optimum[]={7,13,19},prize[]={100,300,500};
    for(int level=0;level<3;level++){
        int before=a->save.coins,runs=a->save.hanoi_plays;
        click(a,250+level*384,366);assert((int)a->tower_level==level && a->save.coins==before);
        open_rewards(a);key(a,SDLK_ESCAPE);assert(a->guide==GUIDE_CLOSED && a->scene==HANOI_SETUP && a->save.coins==before);
        click(a,976,598);assert(a->scene==HANOI_GAME && a->tower_active && a->save.coins==before-100);
        assert(!tower_start(a) && a->tower.rods==rods[level] && a->tower.disks==disks[level]);
        assert(a->tower_limit==(level==2?19:0) && !tower_move(a,1,2));
        if(level<2){
            key(a,SDLK_h);assert(a->tower.hint_from>=0);
            key(a,SDLK_1);key(a,SDLK_2);assert(a->tower.moves==1);key(a,SDLK_u);assert(!a->tower.moves);
        }else{
            key(a,SDLK_h);assert(a->tower.hint_from==-1);
            key(a,SDLK_F1);snap(a,"hanoi_guide");
            click(a,990,594);key(a,SDLK_1);assert(a->guide==GUIDE_REWARDS && a->tower.selected==-1);snap(a,"rewards_hanoi");
            click(a,634,596);assert(a->guide==GUIDE_CLOSED);
        }
        click(a,82,54);assert(a->leave_action==LEAVE_SCREEN);key(a,SDLK_ESCAPE);
        assert(a->scene==HANOI_GAME && a->tower_active && a->save.coins==before-100);
        solve_board(a);
        assert(a->tower_result==1 && a->tower.moves==optimum[level] && a->tower_payout==prize[level]);
        assert(a->save.hanoi_plays==runs+1 && a->save.coins==before-100+prize[level]);
        assert(!tower_move(a,0,1));open_rewards(a);key(a,SDLK_F1);assert(a->save.coins==before-100+prize[level]);
        if(level==2)snap(a,"hanoi_result");
        if(level==1){click(a,915,597);assert(a->scene==HANOI_SETUP && !a->leave_action);}
        else back(a,HANOI_SETUP);
    }
    int before=a->save.coins,runs=a->save.hanoi_plays;
    assert(tower_start(a));key(a,SDLK_1);key(a,SDLK_2);key(a,SDLK_u);assert(a->tower.moves==1);
    for(int i=1;i<19;i++)assert(tower_move(a,i%2?1:0,i%2?0:1));
    assert(!a->tower_active && a->tower_result==-1 && !a->tower_payout && a->save.coins==before-100 && a->save.hanoi_plays==runs+1);
    click(a,80,54);assert(a->scene==HANOI_SETUP && !a->leave_action);
    assert(tower_start(a));int after_entry=a->save.coins;open_rewards(a);
    close_event(a);assert(a->guide==GUIDE_REWARDS && a->leave_action==LEAVE_APP && a->running);
    key(a,SDLK_ESCAPE);assert(a->guide==GUIDE_REWARDS && !a->leave_action && a->tower_active);
    key(a,SDLK_ESCAPE);assert(a->guide==GUIDE_CLOSED);quit_round(a,HANOI_SETUP);
    assert(!a->tower_active && a->save.coins==after_entry && a->save.hanoi_plays==runs+1);
    back(a,EXTRA_GAMES);back(a,SINGLE);
    puts("PASS: exactly 3 preset boards (rods/rings 3/3, 4/5, 5/7); fixed 100 fee, 100/300/500 paid once, net 0/200/400; hard loss and forfeits");
}
static void menu_navigation(App *a){
    app_go(a,LOBBY);click(a,703,585);assert(a->scene==SETTINGS);click(a,84,55);assert(a->scene==LOBBY && !a->leave_action);
    app_go(a,INVENTORY);a->buying=true;a->buy_id=1;key(a,SDLK_ESCAPE);assert(!a->buying && a->scene==INVENTORY && !a->leave_action);
    back(a,LOBBY);app_go(a,REVIEW);back(a,LOBBY);app_go(a,SETUP);back(a,SINGLE);
    app_go(a,TUTORIAL);back(a,SINGLE);app_go(a,STUDY_HUB);back(a,LOBBY);
    back(a,TITLE);key(a,SDLK_SPACE);
    puts("PASS: Back and Esc immediately leave menus, settings, notebook, inventory, tutorials and learning");
}
static void persistence(App *a,const char *path){
    a->test_mode=false;snprintf(a->save_path,sizeof(a->save_path),"%s",path);assert(save_write(a));
    Save old=a->save;memset(&a->save,0,sizeof(a->save));save_load(a);assert(a->save.coins==old.coins && a->save.owned==old.owned && a->save.skin==old.skin);
    assert(a->save.hanoi_plays==old.hanoi_plays && a->save.background==old.background && a->save.mistakes.count==old.mistakes.count);
    app_go(a,REVIEW);int count=mistake_count(&a->save.mistakes,BOOK_CLAP);assert(count>0);
    click(a,1080,256);save_load(a);assert(mistake_count(&a->save.mistakes,BOOK_CLAP)==count-1);
    FILE *f=fopen(path,"w");assert(f);fputs("369COZY_V12\n150 769 9 50 70 1 0 3 2 4 0 0 0 1 1 3 1 0 2 1 0\n0\n",f);fclose(f);save_load(a);
    assert(a->save.coins==6150 && a->save.skin==0 && !(a->save.owned&768) && a->save.background==1 && !a->save.hanoi_plays);
    assert(save_write(a));save_load(a);assert(a->save.coins==6150);
    f=fopen(path,"w");assert(f);fputs("369COZY_V11\n0 17 4 50 70 1 0 3 2 4 0 0 0 1 1 1 3 0 6 4\n2\n3 9 9 81 2 0\n0 39 0 2 1 0\n",f);fclose(f);save_load(a);
    assert(a->save.coins==100 && a->save.bg_owned==15 && a->save.background==3 && a->save.skin==4);
    assert(a->save.played==3 && a->save.math_plays==4 && a->save.train_plays==6 && (a->save.owned&(1<<5)));
    const MistakeNote *n=mistake_at(&a->save.mistakes,BOOK_CLAP,0);assert(n && n->source==SRC_OLD_CLAP && !strcmp(n->given,"?"));
    remove(path);save_load(a);assert(a->save.coins==100 && a->save.bg_owned==1);
    a->test_mode=true;close_event(a);assert(!a->running && !a->leave_action);
    puts("PASS: V11/V12 migration, single refund, balance/progress/hidden notes persist, immediate quit outside a round");
}
int main(int argc,char **argv){
    if(argc!=2){fprintf(stderr,"Supply a new temporary test save path.\n");return 2;}
    FILE *exists=fopen(argv[1],"rb");if(exists){fclose(exists);return 2;}
    App *a=calloc(1,sizeof(*a));assert(a);if(!app_init(a,true)){fprintf(stderr,"SDL: %s\n",SDL_GetError());return 1;}
    counting(a);lessons(a);matches(a);inventory(a);tower(a);menu_navigation(a);persistence(a,argv[1]);app_destroy(a);free(a);return 0;
}
