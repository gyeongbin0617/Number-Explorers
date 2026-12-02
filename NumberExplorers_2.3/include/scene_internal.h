#ifndef NUMBER_SCENE_INTERNAL_H
#define NUMBER_SCENE_INTERNAL_H
#include "app.h"
/* Both playground pages use the same three-card spread. */
enum { GAME_CARD_COUNT=3, GAME_CARD_X=41, GAME_CARD_GAP=406, GAME_CARD_WIDTH=386,
       GAME_CARD_Y=192, GAME_CARD_HEIGHT=424 };
bool scene_back_header(App *a,const char *title,Scene back);
const char *scene_friend_name(int index);
void guide_frame(App *a,const char *title);
void guide_rules(App *a);
void guide_rewards(App *a);
void scene_title(App *a);
void scene_lobby(App *a);
void scene_single(App *a);
void scene_tutorial(App *a);
void scene_setup(App *a);
void scene_inventory(App *a);
void scene_settings(App *a);
void scene_match(App *a);
void scene_result(App *a);
#endif
