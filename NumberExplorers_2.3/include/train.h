#ifndef NUMBER_TRAIN_H
#define NUMBER_TRAIN_H
#include <stddef.h>
#include "train_rule.h"
#define TRAIN_STAGES 10
typedef struct {
    int stage, start, step, extra, type, negative, answer, options[3], values[6];
    int blank[2], blank_count, filled, level, missed, station_misses, clean_stations, attempts, solved, rewarded;
    unsigned rng;
} Train;
void train_start_level(Train *t, int level, unsigned seed);
void train_question(Train *t);
int train_choose(Train *t, int slot);
void train_next(Train *t);
int train_note_kind(const Train *t);
int train_note_rule(const Train *t);
#endif
