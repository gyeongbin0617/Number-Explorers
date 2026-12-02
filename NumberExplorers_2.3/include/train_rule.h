#ifndef NUMBER_TRAIN_RULE_H
#define NUMBER_TRAIN_RULE_H

#include <stddef.h>

/* Internal sequence rules shared by question generation and review notes. */
void train_rule_build(int start, int sign, int type, int step, int extra, int out[6]);
int train_note_values(int kind, int start, int rule, int out[6]);
void train_hint_text(int rule, int language, char *out, size_t size);

#endif
