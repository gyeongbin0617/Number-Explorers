#ifndef PARTY_APP_H
#define PARTY_APP_H
#define SDL_MAIN_HANDLED
#include "game.h"
#include "i18n.h"
#include "learn.h"
#include "mistakes.h"
#include "hanoi.h"
#include "rewards.h"

#include "train.h"
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#define L(a, s) tr((a)->save.language, (s))
#define WIDTH 1280
#define HEIGHT 720
typedef enum {
    TITLE,
    LOBBY,
    SINGLE,
    TUTORIAL,
    SETUP,
    INVENTORY,
    SETTINGS,
    MATCH,
    RESULT,
    LEARN_SETUP,
    LEARN,
    STUDY_HUB,
    COUNT_STUDY,
    REVIEW,
    TRAIN, EXTRA_GAMES, HANOI_SETUP, HANOI_GAME
} Scene;
typedef enum { GUIDE_CLOSED, GUIDE_RULES, GUIDE_REWARDS } GuidePage;
typedef struct {
    int owned, skin, music, sfx, motion, fullscreen, played, wins, best[4], legacy, language, bg_owned, background;
    int tutorial_seen_mask, train_plays, math_plays, times_plays, coins, hanoi_plays;
    MistakeBook mistakes;
} Save;
typedef struct {
    SDL_Texture *texture;
    char text[512];
    int size, w, h;
} TextCache;
typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *room, *friends, *new_friends;
    TTF_Font *fonts[322];
    TextCache cache[256];
    int cache_next;
    Learn lesson;
    Train train;
    Hanoi tower;
    HanoiLevel tower_level;
    int tower_limit, tower_result, tower_payout;
    bool tower_active;
    int match_start;
    unsigned reward_rng;
    GuidePage guide;
    int leave_action, leave_focus, guide_focus;
    Scene leave_target;
    bool buying;
    int buy_id;
    int train_level, recent_reward, review_group, review_page;
    int counting;
    bool count_auto;
    double count_elapsed;
    int learn_kind, learn_level, learn_operation, learn_table;
    bool show_table, sheet_from_hub;
    Save save;
    Game game;
    Scene scene, settings_back;
    Mode chosen;
    bool running, click, activate, moved, paused, reset_confirm, recorded, test_mode;
    int mx, my, focus, button_count, previous_buttons, players, difficulty, input, shop_tab, shop_category;
    double clock, toast_end;
    char toast[128];
    char base[1024], save_path[1024];
    SDL_AudioDeviceID audio;
    double music_phase, sfx_phase;
    uint64_t audio_samples;
    float sfx_left, sfx_frequency;
} App;
extern const SDL_Color PLUM, CREAM, MUTED, CORAL, MINT, LAVENDER;
bool app_init(App *a, bool headless);
void app_destroy(App *a);
void app_event(App *a, SDL_Event *e);
void app_update(App *a, double dt);
void app_render(App *a);
void app_go(App *a, Scene s);
void app_start(App *a);
void app_finish(App *a);
int app_bot_skin(const App *a, int player);
void app_reset_settings(Save *s);
void app_message(App *a, const char *s);
void app_game_key(App *a, SDL_Keycode key);
void app_note_feedback(App *a);
void review_render(App *a);
void study_render(App *a);
void count_step(App *a,int direction);
void count_update(App *a,double dt);
void train_begin(App *a);
void train_answer(App *a, int choice);
void train_advance(App *a);
void train_render(App *a);
void save_load(App *a);
bool save_write(App *a);
void audio_init(App *a);
void audio_cue(App *a, int cue);

bool ui_header(App *a, const char *title);
void ui_text(App *a, const char *s, int x, int y, int size, SDL_Color c, bool center);
void ui_panel(App *a, int x, int y, int w, int h, SDL_Color c);
void ui_round(App *a, int x, int y, int w, int h, int r, SDL_Color c);
bool ui_button(App *a, const char *s, int x, int y, int w, int h, SDL_Color c, bool enabled);
void ui_avatar(App *a, int index, int x, int y, int size, bool active, bool alive);
void render_scene(App *a);
void ui_background(App *a, int theme, SDL_Rect area);
void guide_toggle(App *a);
void guide_turn(App *a, GuidePage page);
void guide_render(App *a);
void learn_render(App *a);
void learn_begin(App *a);
void learn_choose(App *a, int choice);
void learn_advance(App *a);
enum { LEAVE_NONE, LEAVE_SCREEN, LEAVE_APP, LEAVE_SHEET, LEAVE_BUY };
void request_leave(App *a,int action,Scene target);
void back_request(App *a,Scene target);
void leave_decide(App *a,bool yes);
void leave_render(App *a);
void extra_render(App *a);
void tower_render(App *a);
bool tower_start(App *a);
bool tower_move(App *a,int from,int to);
void tower_key(App *a,SDL_Keycode key);
void count_korean(int n,char *out,size_t cap);
#define SKINS 8
#define BACKDROPS 6
int rounds_total(const Save *s);
int earn_run(App *a,int activity,int rating);
int catalog_price(bool background,int id);
bool catalog_unlocked(const Save *s,int id,int *done,int *need);
bool catalog_select(Save *s,bool background,int id);
void reward_label(App *a,char *out,size_t size);
#define SAY(a,ko,en) ((a)->save.language?(ko):(en))
#endif
