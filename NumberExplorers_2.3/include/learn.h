#ifndef PARTY_LEARN_H
#define PARTY_LEARN_H
#include <stdbool.h>
#include <stdint.h>
enum { LESSON_ARITHMETIC, GAME_TABLES };
enum { OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MIX };
#define LESSON_LENGTH 9
typedef struct {
    int kind, level, operation, table, index, left, right, answer, op, choices[3];
    int attempts, first_correct, order[LESSON_LENGTH], round_table;
    bool solved, hint, rewarded;
    uint32_t rng;
} Learn;
void learn_start(Learn *l,int kind,int level,int operation,int table,uint32_t seed);
void learn_question(Learn *l);
bool learn_answer(Learn *l,int choice);
#endif
