#ifndef NUMBER_MISTAKES_H
#define NUMBER_MISTAKES_H
#include <stdbool.h>
#define MAX_MISTAKES 128
typedef enum { BOOK_CLAP, BOOK_TIMES, BOOK_TRAIN, BOOK_MATH, BOOK_OLD, BOOK_GROUPS } BookGroup;
typedef enum { SRC_BASIC, SRC_ITEMS, SRC_TIMES, SRC_TRAIN, SRC_STUDY, SRC_OLD_CLAP, SRC_OLD_SIDE } NoteSource;
typedef struct {
    int kind, left, right, answer, wrong, reviewed, source;
    char given[32]; /* Decimal choice, or 369 action: n(number), cN, t(timeout), kINPUT, x or ?. */
} MistakeNote;
typedef struct { int count; MistakeNote note[MAX_MISTAKES]; } MistakeBook;
int mistake_group(int source);
int mistake_count(const MistakeBook *book, int group);
const MistakeNote *mistake_at(const MistakeBook *book, int group, int newest_index);
bool mistake_dismiss(MistakeBook *book,int group,int newest_index);
int mistake_legacy_source(int kind);
void mistake_record(MistakeBook *book,int source,int kind,int left,int right,int answer,const char *given);
#endif
