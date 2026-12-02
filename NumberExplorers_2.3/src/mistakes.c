#include "mistakes.h"
#include <stdio.h>
#include <string.h>
int mistake_group(int source) {
    static const int group[]={BOOK_CLAP,BOOK_CLAP,BOOK_TIMES,BOOK_TRAIN,BOOK_MATH,BOOK_CLAP,BOOK_OLD};
    return source>=0 && source<=SRC_OLD_SIDE?group[source]:BOOK_OLD;
}
int mistake_legacy_source(int kind) {
    return kind==0?SRC_OLD_CLAP:kind==5?SRC_OLD_SIDE:kind>=6?SRC_TRAIN:SRC_STUDY;
}
int mistake_count(const MistakeBook *b,int group) {
    int count=0;
    for(int i=0;i<b->count;i++)
        if(b->note[i].wrong>b->note[i].reviewed && (group<0 || mistake_group(b->note[i].source)==group)) count++;
    return count;
}
const MistakeNote *mistake_at(const MistakeBook *b,int group,int index) {
    if(index<0)return NULL;
    for(int i=b->count-1;i>=0;i--)
        if(b->note[i].wrong>b->note[i].reviewed && mistake_group(b->note[i].source)==group && index--==0)return &b->note[i];
    return NULL;
}
bool mistake_dismiss(MistakeBook *b,int group,int index){
    const MistakeNote *n=mistake_at(b,group,index);
    if(!n)return false;
    int i=(int)(n-b->note);memmove(b->note+i,b->note+i+1,(size_t)(b->count-i-1)*sizeof(*n));b->count--;
    return true;
}
void mistake_record(MistakeBook *b,int source,int kind,int left,int right,int answer,const char *given) {
    if(source<0 || source>SRC_OLD_SIDE || kind<0 || kind>15 || left<0 || right<0 || answer<0)return;
    int i=0, previous=0;
    while(i<b->count) {
        MistakeNote *n=&b->note[i];
        if(n->source==source && n->kind==kind && n->left==left && n->right==right && n->answer==answer){previous=n->wrong;break;}
        i++;
    }
    if(i==b->count && b->count==MAX_MISTAKES)i=0;
    if(i<b->count){memmove(&b->note[i],&b->note[i+1],(size_t)(b->count-i-1)*sizeof(b->note[0]));b->count--;}
    MistakeNote *n=&b->note[b->count++];
    *n=(MistakeNote){.kind=kind,.left=left,.right=right,.answer=answer,.wrong=previous<999?previous+1:999,.source=source};
    snprintf(n->given,sizeof(n->given),"%s",given && given[0]?given:"?");
}
