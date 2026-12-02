#ifndef NUMBER_REWARDS_H
#define NUMBER_REWARDS_H
enum { REWARD_CLAP, REWARD_TRAIN, REWARD_TABLES, RUN_STUDY };
enum { COIN_CAP=99999950, COIN_STEP=50, BACKGROUND_PRICE=3000, EARLY_SKIN_PRICE=1500 };
typedef struct {int low,high;} RewardBand;
RewardBand reward_band(int activity,int score);
int draw_reward(int activity,int score,unsigned *rng);
#endif
