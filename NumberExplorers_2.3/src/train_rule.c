#include "train_rule.h"

#include <stdio.h>

/* 0: fixed, 1: growing, 2: shrinking, 3: alternating gaps. */
void train_rule_build(int start, int sign, int type, int step,
                      int extra, int out[6]) {
    out[0] = start;
    for (int index = 1; index < 6; index++) {
        int gap = step;
        if (type == 1) gap = step + (index - 1) * extra;
        else if (type == 2) gap = step - (index - 1) * extra;
        else if (type == 3 && index % 2 == 0) gap = extra;
        out[index] = out[index - 1] + sign * gap;
    }
}

static void decode(int rule,int *type,int *negative,int *step,int *extra){
    int mode=rule>=8000?(rule-8000)/100:rule/1000;
    *type=mode/2;*negative=mode%2;*step=rule>=8000?10:(rule%1000)/100;*extra=rule%100;
}
int train_note_values(int kind, int start, int rule, int out[6]) {
    int position = kind - 10;
    int type,negative,step,extra;decode(rule,&type,&negative,&step,&extra);
    if (position < 1 || position > 5 || type < 0 || type > 3 ||
        step < 1 || step > 20 || extra < 0 || extra > 30) return -1;
    train_rule_build(start, negative ? -1 : 1, type, step, extra, out);
    return position;
}
void train_hint_text(int rule, int language, char *out, size_t size) {
    int type,negative,step,extra;decode(rule,&type,&negative,&step,&extra);
    const char *word = language ? (negative ? "빼기" : "더하기")
                                : (negative ? "subtract" : "add");
    if (type == 0) {
        if (language) snprintf(out, size, "힌트: 매번 %d씩 %s", step, word);
        else snprintf(out, size, "Hint: %s %d each time", word, step);
    } else if (type == 1) {
        snprintf(out, size, language ? "힌트: %s하는 수가 %d씩 커져요"
                                     : "Hint: the amount you %s grows by %d", word, extra);
    } else if (type == 2) {
        snprintf(out, size, language ? "힌트: %s하는 수가 %d씩 작아져요"
                                     : "Hint: the amount you %s shrinks by %d", word, extra);
    } else {
        snprintf(out, size, language ? "힌트: %d와 %d씩 번갈아 %s"
                                     : "Hint: alternate %d and %d as you %s",
                 step, extra, word);
    }
}
