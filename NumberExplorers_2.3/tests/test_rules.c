/* Standalone C tests: no SDL or game window required. */
#include "game.h"
#include "learn.h"
#include "train.h"
#include "mistakes.h"
#include "number_range.h"
#include "hanoi.h"
#include "rewards.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int slot(const int *v,int answer){int n=0,found=-1;for(int k=0;k<3;k++){assert(v[k]>=0 && v[k]<=NUMBER_MAX);if(v[k]==answer){found=k;n++;}}assert(n==1 && v[0]!=v[1] && v[0]!=v[2] && v[1]!=v[2]);return found;}
static void arithmetic(void){
    int questions=0,max_seen=0,saw=0;
    for(unsigned seed=1;seed<=512;seed++)for(int level=0;level<3;level++)for(int op=0;op<=OP_MIX;op++){
        Learn l;learn_start(&l,LESSON_ARITHMETIC,level,op,0,seed);int mask=0,cap=(int[]){10,50,100}[level];
        for(int j=0;j<9;j++){
            int check=l.op==OP_ADD?l.left+l.right:l.op==OP_SUB?l.left-l.right:l.op==OP_MUL?l.left*l.right:l.left/l.right;
            assert(l.left>=0 && l.left<=cap && l.right>=0 && l.right<=cap && l.answer==check && l.answer>=0 && l.answer<=cap);
            if(l.op==OP_DIV)assert(l.right>0 && l.left%l.right==0);
            for(int k=0;k<3;k++)assert(l.choices[k]<=cap);
            int c=slot(l.choices,l.answer);assert(learn_answer(&l,c));assert(!learn_answer(&l,c));
            if(l.answer==100)max_seen=1;
            if(l.left==100 || l.right==100)saw=1;
            mask|=1<<l.op;questions++;
            if(j<8){l.index++;learn_question(&l);}
        }assert(l.first_correct==9 && (op!=OP_MIX || mask==15));
    }
    assert(max_seen && saw);printf("PASS: %d arithmetic questions across all ranges; exact integer division, choices, 100 boundary\n",questions);
}
static void tables(void){
    for(int t=2;t<=9;t++)for(unsigned seed=1;seed<=32;seed++){
        Learn l;learn_start(&l,GAME_TABLES,2,OP_MUL,t,seed);int mask=0;
        for(int j=0;j<9;j++){
            assert(l.left==t && l.right>=1 && l.right<=9 && l.answer==t*l.right && l.answer<=81);
            mask|=1<<l.right;int c=slot(l.choices,l.answer);
            if(j==0)assert(!learn_answer(&l,(c+1)%3));
            assert(learn_answer(&l,c));if(j<8){l.index++;learn_question(&l);}
        }assert(mask==0x3fe && l.first_correct==8);
    }puts("PASS: each selected table includes all nine distinct facts, including 9 x 9 = 81");
}
static void trains(void){
    int stations=0,saw_min=0,saw_max=0,saw_ten=0,mask=0,second[6]={0};
    for(unsigned seed=1;seed<=256;seed++)for(int level=0;level<3;level++){
        Train t;train_start_level(&t,level,seed);
        for(int j=0;j<10;j++){
            for(int n=0;n<6;n++){assert(t.values[n]>=0 && t.values[n]<=100);saw_min|=t.values[n]==0;saw_max|=t.values[n]==100;}
            saw_ten|=t.step==10;mask|=1<<t.type;if(level==2)second[t.blank[1]]=1;
            while(!t.solved){int v[6],b=train_note_values(train_note_kind(&t),t.start,train_note_rule(&t),v);
                assert(b==t.blank[t.filled] && !memcmp(t.values,v,sizeof(v)) && t.answer==v[b]);
                int c=slot(t.options,t.answer);
                if(j==0)assert(train_choose(&t,(c+1)%3)==0);
                assert(train_choose(&t,c)>0);
            }
            stations++;train_next(&t);
        }
        assert(t.stage==10 && t.clean_stations==9 && train_choose(&t,0)==-1);
    }
    assert(saw_min && saw_max && saw_ten && mask==15 && second[3] && second[4] && second[5]);
    printf("PASS: %d train stations; all rules and 0/100 boundaries, middle blanks, saved rule reconstruction\n",stations);
}
static void clap(void){
    assert(game_claps(30,NORMAL_RULE)==1 && game_claps(33,NORMAL_RULE)==2 && game_claps(100,NORMAL_RULE)==0);
    for(int mode=0;mode<2;mode++){
        Game g;game_start(&g,(Mode)mode,4,0,false,71);g.phase=TURN;g.value=99;g.current=0;
        for(int j=0;j<g.count;j++)memset(g.p[j].inventory,0,sizeof(g.p[j].inventory));
        game_submit(&g,game_expected(&g));game_update(&g,2.0);assert(g.value==100 && g.phase==TURN);
        game_submit(&g,0);game_update(&g,2.0);assert(g.phase==TURN && g.value==101);
        g.value=9999;g.current=0;assert(game_expected(&g)==4);game_submit(&g,4);game_update(&g,2.0);
        assert(g.phase==TURN && g.value==COUNT_MAX);game_submit(&g,0);game_update(&g,2.0);
        assert(g.phase==FINISHED && g.value==COUNT_MAX && g.won);
    }
    puts("PASS: both 369 modes continue at 101 and stop after 10,000");
}
static void notes(void){
    MistakeBook b={0};
    mistake_record(&b,SRC_TIMES,3,3,4,12,"11");mistake_record(&b,SRC_STUDY,3,3,4,12,"10");
    mistake_record(&b,SRC_TIMES,3,3,4,12,"13");
    assert(mistake_count(&b,BOOK_TIMES)==1 && mistake_count(&b,BOOK_MATH)==1);
    const MistakeNote *t=mistake_at(&b,BOOK_TIMES,0);assert(t && t->wrong==2 && !strcmp(t->given,"13"));
    const MistakeNote *m=mistake_at(&b,BOOK_MATH,0);assert(m && !strcmp(m->given,"10"));
    assert(!mistake_at(&b,BOOK_TRAIN,0));
    assert(mistake_dismiss(&b,BOOK_TIMES,0) && !mistake_count(&b,BOOK_TIMES) && mistake_count(&b,BOOK_MATH)==1);
    assert(!mistake_dismiss(&b,BOOK_TIMES,0));mistake_record(&b,SRC_TIMES,3,3,4,12,"14");
    assert(mistake_at(&b,BOOK_TIMES,0)->wrong==1);
    puts("PASS: notebook grouping, dismissal and recurrence");
}
static void towers(void){
    const int best[3][3]={{7,5,5},{31,13,11},{127,25,19}};
    for(int d=0;d<3;d++)for(int r=3;r<=5;r++){
        Hanoi h;hanoi_start_ex(&h,3+2*d,r);
        assert(hanoi_minimum(h.disks,r)==best[d][r-3]);assert(!hanoi_move(&h,1,0));
        while(!h.done){int from,to;assert(hanoi_hint(&h,&from,&to));assert(hanoi_move(&h,from,to));
            assert(h.moves<=best[d][r-3]);}
        assert(h.moves==best[d][r-3] && !hanoi_undo(&h));
    }
    puts("PASS: shortest path verified for all 9 Hanoi ring/rod combinations");
}
static void rewards(void){
    const int cases[][4]={{REWARD_CLAP,10,100,300},{REWARD_CLAP,11,100,500},{REWARD_TABLES,4,100,200},
       {REWARD_TABLES,5,200,350},{REWARD_TABLES,7,200,350},{REWARD_TABLES,8,350,500},
       {REWARD_TRAIN,0,100,200},{REWARD_TRAIN,5,200,350},{REWARD_TRAIN,10,350,500},{RUN_STUDY,9,0,0}};
    unsigned rng=2917;
    for(unsigned k=0;k<sizeof(cases)/sizeof(cases[0]);k++){
        const int *c=cases[k];unsigned mask=0;RewardBand b=reward_band(c[0],c[1]);assert(b.low==c[2] && b.high==c[3]);
        for(int i=0;i<3000;i++){int n=draw_reward(c[0],c[1],&rng);assert(n>=c[2] && n<=c[3] && !(n%50));
            mask|=1u<<((n-c[2])/50);}
        assert(mask==(1u<<((c[3]-c[2])/50+1))-1);
    }
    puts("PASS: reward thresholds, every permitted 50-coin increment, no study payout");
}
int main(void){arithmetic();tables();trains();clap();notes();rewards();towers();return 0;}
