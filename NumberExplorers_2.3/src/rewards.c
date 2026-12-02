#include "rewards.h"
#include <stdint.h>
RewardBand reward_band(int activity,int score){
    if(activity==REWARD_CLAP)return (RewardBand){100,score>10?500:300};
    if(activity==REWARD_TRAIN || activity==REWARD_TABLES){
        if(score<5)return (RewardBand){100,200};
        if(score<8)return (RewardBand){200,350};
        return (RewardBand){350,500};
    }
    return (RewardBand){0,0};
}
int draw_reward(int activity,int score,unsigned *rng){
    RewardBand band=reward_band(activity,score);
    if(band.low==band.high)return band.low;
    uint32_t slots=(uint32_t)((band.high-band.low)/COIN_STEP+1);
    uint32_t x=*rng?*rng:0x478c61e3u,limit=UINT32_MAX-UINT32_MAX%slots;
    do{x^=x<<13;x^=x>>17;x^=x<<5;}while(x>limit);
    *rng=x;return band.low+COIN_STEP*(int)((x-1)%slots);
}
