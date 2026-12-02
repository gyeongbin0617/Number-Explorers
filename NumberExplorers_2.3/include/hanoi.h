#ifndef NUMBER_HANOI_H
#define NUMBER_HANOI_H
#include <stdbool.h>
typedef enum { HANOI_EASY, HANOI_NORMAL, HANOI_HARD, HANOI_LEVEL_COUNT } HanoiLevel;
enum { HANOI_ENTRY_FEE = 100 };
typedef struct { const char *ko,*en; int rods,disks,payout; bool optimal_only; } HanoiPreset;
const HanoiPreset *hanoi_preset(int level);
typedef struct {
    int disks,rods,peg[5][7],count[5],selected,moves,history[512][2],history_count,hint_from,hint_to;
    bool done;
} Hanoi;
void hanoi_start_ex(Hanoi *h,int disks,int rods);
int hanoi_minimum(int disks,int rods);
bool hanoi_move(Hanoi *h,int from,int to);
bool hanoi_undo(Hanoi *h);
bool hanoi_hint(const Hanoi *h,int *from,int *to);
#endif
