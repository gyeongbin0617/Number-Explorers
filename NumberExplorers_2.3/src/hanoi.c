#include "hanoi.h"
#include <string.h>
#include <stdlib.h>

/* Setup, the play board and the reward guide share these three challenges. */
const HanoiPreset *hanoi_preset(int level){
    static const HanoiPreset levels[HANOI_LEVEL_COUNT]={
        [HANOI_EASY]   = {"쉬움",   "Easy",   3,3,100,false},
        [HANOI_NORMAL] = {"보통",   "Normal", 4,5,300,false},
        [HANOI_HARD]   = {"어려움", "Hard",   5,7,500,true}
    };
    return level>=0 && level<HANOI_LEVEL_COUNT?&levels[level]:NULL;
}
void hanoi_start_ex(Hanoi *h,int disks,int rods) {
    memset(h,0,sizeof(*h));
    h->disks=disks>=7?7:disks>=5?5:3;
    h->rods=rods>=5?5:rods>=4?4:3;
    h->count[0]=h->disks;
    for(int i=0;i<h->disks;i++)h->peg[0][i]=h->disks-i;
    h->selected=h->hint_from=h->hint_to=-1;
}
int hanoi_minimum(int disks,int rods) {
    if(disks<1 || disks>7 || rods<3 || rods>5)return 0;
    int best[6][8]={0};
    for(int n=1;n<=7;n++)best[3][n]=(1<<n)-1;
    for(int r=4;r<=5;r++) for(int n=1;n<=7;n++) {
        best[r][n]=best[r-1][n];
        for(int k=1;k<n;k++) {
            int moves=2*best[r][k]+best[r-1][n-k];
            if(moves<best[r][n])best[r][n]=moves;
        }
    }
    return best[rods][disks];
}
bool hanoi_move(Hanoi *h,int from,int to) {
    if(h->done || from<0 || from>=h->rods || to<0 || to>=h->rods || from==to || !h->count[from])return false;
    int disk=h->peg[from][h->count[from]-1];
    if(h->count[to] && h->peg[to][h->count[to]-1]<disk)return false;
    if(h->history_count==512){memmove(h->history,h->history+1,511*sizeof(h->history[0]));h->history_count--;}
    h->history[h->history_count][0]=from;h->history[h->history_count++][1]=to;
    h->count[from]--;h->peg[to][h->count[to]++]=disk;
    h->moves++;h->selected=h->hint_from=h->hint_to=-1;
    h->done=h->count[h->rods-1]==h->disks;
    return true;
}
bool hanoi_undo(Hanoi *h) {
    if(h->done || !h->history_count)return false;
    int from=h->history[--h->history_count][0],to=h->history[h->history_count][1];
    h->peg[from][h->count[from]++]=h->peg[to][--h->count[to]];
    h->moves--;h->selected=h->hint_from=h->hint_to=-1;return true;
}
/* Shortest path from any legal state, including detours, for three to five rods. */
bool hanoi_hint(const Hanoi *h,int *from,int *to) {
    if(h->done || h->rods<3 || h->rods>5)return false;
    int power[8]={1},capacity=1,start=0,goal=0;
    for(int i=1;i<=h->disks;i++)power[i]=power[i-1]*h->rods;
    capacity=power[h->disks];
    for(int p=0;p<h->rods;p++)for(int i=0;i<h->count[p];i++)start+=p*power[h->peg[p][i]-1];
    for(int i=0;i<h->disks;i++)goal+=(h->rods-1)*power[i];
    if(start==goal)return false;
    int *queue=malloc((size_t)capacity*sizeof(int));
    int *first_from=malloc((size_t)capacity*sizeof(int));
    int *first_to=malloc((size_t)capacity*sizeof(int));
    unsigned char *seen=calloc((size_t)capacity,1);
    if(!queue || !first_from || !first_to || !seen) {
        free(queue);free(first_from);free(first_to);free(seen);return false;
    }
    int head=0,tail=0;bool found=false;
    queue[tail++]=start;seen[start]=1;
    while(head<tail && !found) {
        int state=queue[head++],top[5]={0},v=state;
        for(int disk=1;disk<=h->disks;disk++){int p=v%h->rods;v/=h->rods;if(!top[p])top[p]=disk;}
        for(int a=0;a<h->rods && !found;a++)for(int b=0;b<h->rods;b++) {
            if(a==b || !top[a] || (top[b] && top[b]<top[a]))continue;
            int next=state+(b-a)*power[top[a]-1];
            if(seen[next])continue;
            seen[next]=1;queue[tail++]=next;
            first_from[next]=state==start?a:first_from[state];
            first_to[next]=state==start?b:first_to[state];
            if(next==goal){*from=first_from[next];*to=first_to[next];found=true;break;}
        }
    }
    free(queue);free(first_from);free(first_to);free(seen);return found;
}
