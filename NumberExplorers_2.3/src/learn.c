#include "learn.h"
#include "number_range.h"
#include <string.h>
static uint32_t draw(Learn *l){uint32_t x=l->rng;x^=x<<13;x^=x>>17;x^=x<<5;return l->rng=x;}
static int pick(Learn *l,int a,int b){return a+(int)(draw(l)%(uint32_t)(b-a+1));}
static void shuffle(Learn *l,int *v,int n){while(n>1){int j=pick(l,0,n-1),t=v[--n];v[n]=v[j];v[j]=t;}}
void learn_question(Learn *l){
    l->solved=l->hint=false;l->attempts=0;
    int limit=(int[]){10,50,NUMBER_MAX}[l->level];
    if(l->kind==GAME_TABLES){
        l->op=OP_MUL;l->left=l->round_table;l->right=l->order[l->index];l->answer=l->left*l->right;
        limit=81;
    }else{
        l->op=l->operation==OP_MIX?((l->index+l->round_table)%4):l->operation;
        if(l->op==OP_ADD || l->op==OP_SUB){
            int whole=pick(l,1,limit),part=pick(l,0,whole);
            if(l->op==OP_ADD){l->left=part;l->right=whole-part;l->answer=whole;}
            else {l->left=whole;l->right=part;l->answer=whole-part;}
        }else{
            int factor=pick(l,2,limit<10?limit:10);
            int ceiling=limit/factor; if(ceiling>10)ceiling=10;
            int other=pick(l,1,ceiling);
            if(l->op==OP_MUL){l->left=factor;l->right=other;l->answer=factor*other;}
            else{l->left=factor*other;l->right=factor;l->answer=other;}
        }
    }
    l->choices[0]=l->answer;
    for(int i=1;i<3;i++){
        int v,min=l->answer>4?l->answer-4:0,max=l->answer+4<limit?l->answer+4:limit;
        do{v=pick(l,min,max);}while(v==l->answer || (i==2 && v==l->choices[1]));
        l->choices[i]=v;
    }
    shuffle(l,l->choices,3);
}
void learn_start(Learn *l,int kind,int level,int op,int table,uint32_t seed){
    memset(l,0,sizeof(*l));l->rng=seed?seed:1234567u;l->kind=kind==GAME_TABLES?GAME_TABLES:LESSON_ARITHMETIC;
    l->level=level<0?0:level>2?2:level;l->operation=op<0||op>OP_MIX?OP_MIX:op;
    l->table=table>=2 && table<=9?table:0;
    l->round_table=l->kind==GAME_TABLES?(l->table?l->table:pick(l,2,9)):pick(l,0,3);
    for(int i=0;i<LESSON_LENGTH;i++)l->order[i]=i+1;
    if(l->kind==GAME_TABLES)shuffle(l,l->order,LESSON_LENGTH);
    learn_question(l);
}
bool learn_answer(Learn *l,int choice){
    if(l->solved || l->index>=LESSON_LENGTH || choice<0 || choice>=3)return false;
    bool ok=l->choices[choice]==l->answer;
    if(ok){if(!l->attempts && !l->hint)l->first_correct++;l->solved=true;}else l->hint=true;
    l->attempts++;return ok;
}
