#include "app.h"
#include <stdio.h>
#include <string.h>
void app_note_feedback(App *a){
    Game *g=&a->game;if(g->last_player!=0 || g->success)return;
    char given[32];
    if(g->submitted==-99)snprintf(given,sizeof(given),"t");
    else if(g->typing)snprintf(given,sizeof(given),"k%.20s",g->typed);
    else if(g->submitted>0)snprintf(given,sizeof(given),"c%d",g->submitted);
    else if(g->submitted==0)snprintf(given,sizeof(given),"n");
    else snprintf(given,sizeof(given),"m%d",g->claps);
    mistake_record(&a->save.mistakes,g->mode==ITEMS?SRC_ITEMS:SRC_BASIC,0,g->value,g->rule,g->last_answer,given);
    if(!save_write(a))app_message(a,"Could not save progress. Check folder access.");
}
static const char *source_name(App *a,int s){
    const char *ko[]={"369 기본전","369 아이템전","구구단","숫자 기차","사칙연산 학습","이전 369","이전 게임"};
    const char *en[]={"369 classic","369 items","Times tables","Number train","Math practice","Legacy 369","Legacy game"};
    return a->save.language?ko[s]:en[s];
}
static void question(App *a,const MistakeNote *n,char *b,size_t sz){
    if(n->kind==0){
        snprintf(b,sz,SAY(a,"숫자 %d  ·  %s","Number %d  /  %s"),n->left,n->right<=RUSH?L(a,rule_name((Rule)n->right)):"369");return;
    }
    if(n->kind>=11){
        int v[6],k=train_note_values(n->kind,n->left,n->right,v);
        if(k<0){snprintf(b,sz,"%s",SAY(a,"이전 기차 문제","Earlier number train"));return;}
        b[0]=0;for(int i=0;i<6;i++){char piece[32];if(i==k)snprintf(piece,sizeof(piece),"[?]");else snprintf(piece,sizeof(piece),"%d",v[i]);
            size_t m=strlen(b);if(m<sz)snprintf(b+m,sz-m,"%s%s",i?"  →  ":"",piece);}
        return;
    }
    if(n->kind>=6){
        int step=n->kind==6||n->kind==8?n->right:-n->right;
        int grow=n->kind>=8?(step>0?1:-1):0;
        if(n->kind<=7 && n->answer==n->left+3*step)snprintf(b,sz,"%d  →  %d  →  %d  →  [?]",n->left,n->left+step,n->left+2*step);
        else snprintf(b,sz,"%d  →  %d  →  %d  →  %d  →  [?]",n->left,n->left+step,n->left+2*step+grow,n->left+3*step+3*grow);
        return;
    }
    const char *op[]={"","+","−","×","÷","+"};snprintf(b,sz,"%d %s %d = ?",n->left,op[n->kind],n->right);
}
static void describe_clap(App *a,const MistakeNote *n,bool correct,char *b,size_t size){
    const char *s=n->given;
    if(correct){if(n->answer)snprintf(b,size,SAY(a,"박수 %d번","%d clap(s)"),n->answer);else snprintf(b,size,SAY(a,"%d 말하기","say %d"),n->left);return;}
    switch(s[0]){
    case 'n':snprintf(b,size,SAY(a,"%d 말하기","say %d"),n->left);break;
    case 'c':snprintf(b,size,SAY(a,"박수 %s번","%s clap(s)"),s+1);break;
    case 'm':snprintf(b,size,SAY(a,"박수 %s번 뒤 숫자 버튼","%s claps, then Say"),s+1);break;
    case 't':snprintf(b,size,"%s",SAY(a,"시간 초과","time ran out"));break;
    case 'k':if(s[1] && strspn(s+1,"C")==strlen(s+1))snprintf(b,size,SAY(a,"박수 %d번","%d clap(s)"),(int)strlen(s+1));
             else snprintf(b,size,SAY(a,"입력 %s","typed %s"),s+1);
             break;
    default:snprintf(b,size,"%s",SAY(a,"기록 없음","not recorded"));break;
    }
}
void review_render(App *a){
    if(ui_header(a,"REVIEW MISTAKES")){back_request(a,LOBBY);return;}
    int groups=mistake_count(&a->save.mistakes,BOOK_OLD)?5:4;
    const char *ko[]={"369","구구단","숫자 기차","사칙연산 학습","이전 게임"},*en[]={"369","Times tables","Number train","Math practice","Legacy games"};
    if(a->review_group>=groups){a->review_group=BOOK_CLAP;a->review_page=0;}
    int width=1120/groups;
    for(int i=0;i<groups;i++){
        char b[82];snprintf(b,sizeof(b),"%s  ·  %d",a->save.language?ko[i]:en[i],mistake_count(&a->save.mistakes,i));
        if(ui_button(a,b,80+i*width,124,width-12,49,a->review_group==i?CORAL:CREAM,true)){a->review_group=i;a->review_page=0;return;}
    }
    int count=mistake_count(&a->save.mistakes,a->review_group),pages=(count+2)/3;
    if(a->review_page>=pages)a->review_page=pages?pages-1:0;
    if(!count){ui_panel(a,188,210,904,386,CREAM);ui_avatar(a,a->save.skin,563,243,152,true,true);
        ui_text(a,SAY(a,"남은 오답이 없어요","No mistakes left in this mode"),640,422,29,PLUM,true);
        ui_text(a,SAY(a,"위에서 다른 모드를 골라 볼 수 있어요.","Choose another mode above to see its entries."),640,500,20,MUTED,true);return;}
    for(int row=0;row<3;row++){
        const MistakeNote *n=mistake_at(&a->save.mistakes,a->review_group,a->review_page*3+row);if(!n)break;
        int y=196+row*134;char q[200],mine[90],answer[90],msg[240],label[110];
        ui_panel(a,81,y,1118,118,CREAM);
        ui_round(a,105,y+17,188,38,16,row%2?LAVENDER:MINT);ui_text(a,source_name(a,n->source),199,y+23,17,PLUM,true);
        snprintf(label,sizeof(label),SAY(a,"%d번 틀림","%d missed"),n->wrong);ui_text(a,label,199,y+72,16,MUTED,true);
        question(a,n,q,sizeof(q));ui_text(a,q,320,y+13,24,PLUM,false);
        if(!n->kind){describe_clap(a,n,false,mine,sizeof(mine));describe_clap(a,n,true,answer,sizeof(answer));}
        else{snprintf(mine,sizeof(mine),"%s",!strcmp(n->given,"?")?SAY(a,"기록 없음","not recorded"):n->given);snprintf(answer,sizeof(answer),"%d",n->answer);}
        snprintf(msg,sizeof(msg),SAY(a,"내 답: %s      정답: %s","Your answer: %s      Correct: %s"),mine,answer);
        SDL_Rect area={310,y+4,680,107};SDL_RenderSetClipRect(a->renderer,&area);
        ui_text(a,msg,320,y+65,18,PLUM,false);SDL_RenderSetClipRect(a->renderer,NULL);
        if(ui_button(a,SAY(a,"이해했어요","Got it"),1002,y+37,176,48,MINT,true)){
            MistakeBook before=a->save.mistakes;
            if(mistake_dismiss(&a->save.mistakes,a->review_group,a->review_page*3+row) && !save_write(a)){
                a->save.mistakes=before;app_message(a,"Could not save progress. Check folder access.");
            }
            return;
        }
    }
    char page[40];snprintf(page,sizeof(page),"%d / %d",a->review_page+1,pages);
    if(ui_button(a,"<",425,629,122,44,LAVENDER,a->review_page>0))a->review_page--;
    ui_text(a,page,640,634,21,PLUM,true);
    if(ui_button(a,">",733,629,122,44,MINT,a->review_page+1<pages))a->review_page++;
}
