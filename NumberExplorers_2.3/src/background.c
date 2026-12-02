#include "app.h"
#include <math.h>
/* Original code-drawn scenery. The same renderer is used for previews and play. */
static SDL_Color rgb(int r,int g,int b){return (SDL_Color){r,g,b,255};}
static void box(App*a,SDL_Rect v,int x,int y,int w,int h,SDL_Color c){
 SDL_Rect q={v.x+x*v.w/1280,v.y+y*v.h/720,w*v.w/1280+1,h*v.h/720+1};
 SDL_SetRenderDrawColor(a->renderer,c.r,c.g,c.b,c.a);SDL_RenderFillRect(a->renderer,&q);
}
static void oval(App*a,SDL_Rect v,int x,int y,int rx,int ry,SDL_Color c){
 SDL_SetRenderDrawColor(a->renderer,c.r,c.g,c.b,c.a);
 int cy=v.y+y*v.h/720,cx=v.x+x*v.w/1280,hy=ry*v.h/720,wx=rx*v.w/1280;
 if(hy<1)hy=1;
 for(int j=-hy;j<=hy;j++){int d=(int)(wx*sqrt(1.0-(double)j*j/(hy*hy)));SDL_RenderDrawLine(a->renderer,cx-d,cy+j,cx+d,cy+j);}
}
void ui_background(App*a,int theme,SDL_Rect v){
 if(theme==0){SDL_RenderCopy(a->renderer,a->room,NULL,&v);return;}
 SDL_Rect old;SDL_RenderGetClipRect(a->renderer,&old);SDL_bool clipped=SDL_RenderIsClipEnabled(a->renderer);SDL_RenderSetClipRect(a->renderer,&v);
 SDL_Color top=theme==1?rgb(181,221,225):theme==2?rgb(231,169,167):rgb(68,69,112);
 SDL_Color low=theme==1?rgb(246,243,206):theme==2?rgb(255,225,171):rgb(158,143,190);
 if(theme==4){top=rgb(105,179,209);low=rgb(245,229,185);}
 if(theme==5){top=rgb(42,71,90);low=rgb(119,158,139);}
 for(int y=0;y<720;y+=3)box(a,v,0,y,1280,3,rgb(top.r+(low.r-top.r)*y/720,top.g+(low.g-top.g)*y/720,top.b+(low.b-top.b)*y/720));
 if(theme==1){
  oval(a,v,1050,140,68,68,rgb(255,237,172));
  for(int i=0;i<4;i++){int x=120+i*300,y=100+(i%2)*75;oval(a,v,x,y,80,25,CREAM);oval(a,v,x+25,y-18,43,29,CREAM);}
  oval(a,v,260,650,650,260,rgb(157,194,149));oval(a,v,1100,710,780,270,rgb(190,211,158));
  box(a,v,80,300,22,260,rgb(163,128,103));oval(a,v,90,280,115,140,rgb(130,173,143));
  box(a,v,1170,270,24,285,rgb(163,128,103));oval(a,v,1180,250,125,145,rgb(140,185,150));
  for(int i=0;i<32;i++){int x=(i*193+45)%1280,y=535+(i*37)%180;oval(a,v,x,y,7,7,i%2?CREAM:rgb(238,171,174));oval(a,v,x,y,2,3,rgb(233,189,94));}
  box(a,v,420,610,440,95,rgb(248,225,207));for(int i=0;i<11;i++)box(a,v,420+i*40,610,17,95,rgb(237,187,174));for(int i=0;i<3;i++)box(a,v,420,618+i*32,440,11,rgb(250,239,216));
 }else if(theme==2){
  oval(a,v,965,300,85,85,rgb(255,232,172));box(a,v,0,375,1280,345,rgb(132,179,185));
  for(int i=0;i<12;i++){int w=85+i*16;box(a,v,965-w/2,390+i*15,w,5,rgb(243,212,174));}
  for(int i=0;i<8;i++)box(a,v,(i*213)%1000,410+i*23,150,3,rgb(180,212,209));
  oval(a,v,680,890,1200,340,rgb(244,216,180));oval(a,v,200,810,650,240,rgb(255,229,193));
  box(a,v,175,435,8,205,rgb(155,118,103));oval(a,v,179,438,112,57,rgb(222,150,150));box(a,v,65,438,230,65,rgb(132,179,185));
  for(int i=0;i<8;i++)oval(a,v,330+i*109,637+(i%3)*24,12,6,rgb(219,173,155));
 }else if(theme==4){
  oval(a,v,1004,138,74,74,rgb(255,232,164));
  for(int i=0;i<9;i++){int x=(99+i*191)%1330,y=85+(i*71)%235;
      oval(a,v,x,y,95,29,CREAM);oval(a,v,x+22,y-22,50,37,CREAM);}
  oval(a,v,160,748,640,290,rgb(143,180,183));oval(a,v,1100,761,750,320,rgb(113,162,160));
  for(int i=0;i<7;i++){int x=i*209;box(a,v,x,492,32,215,rgb(119,106,119));box(a,v,x-10,491,52,22,rgb(151,134,126));}
  box(a,v,0,477,1280,28,rgb(119,105,119));box(a,v,0,467,1280,9,rgb(92,83,102));
  for(int i=0;i<4;i++){int x=294+i*133;box(a,v,x,389,121,63,i%2?rgb(230,138,114):rgb(239,193,122));
      for(int k=0;k<3;k++)box(a,v,x+12+k*36,399,24,22,rgb(211,239,235));
      oval(a,v,x+25,453,13,13,PLUM);oval(a,v,x+92,453,13,13,PLUM);}
  oval(a,v,190,853,1000,209,rgb(116,171,143));oval(a,v,1170,845,680,203,rgb(146,193,157));
 }else if(theme==5){
  oval(a,v,1052,116,44,44,rgb(239,227,180));
  for(int i=0;i<12;i++){int x=i*121-30;box(a,v,x,288,22,272,rgb(69,104,107));oval(a,v,x+9,255+(i%3)*19,95,125,rgb(73,118,116));}
  oval(a,v,160,735,650,295,rgb(64,115,99));oval(a,v,1120,712,700,282,rgb(71,129,106));
  oval(a,v,650,689,430,110,rgb(94,155,149));oval(a,v,654,698,325,70,rgb(114,169,158));
  for(int i=0;i<34;i++){int x=(i*193+85)%1280,y=258+(i*93)%390;
      oval(a,v,x,y,9,9,rgb(154,176,117));oval(a,v,x,y,4,4,rgb(252,230,149));}
 }else{
  for(int i=0;i<70;i++){int x=(i*197+39)%1280,y=(i*83+30)%480;int size=i%5==0?4:2;oval(a,v,x,y,size,size,CREAM);if(size==4){box(a,v,x-8,y,17,1,CREAM);box(a,v,x,y-8,1,17,CREAM);}}
  oval(a,v,1040,145,65,65,rgb(255,236,191));oval(a,v,1062,126,60,60,rgb(83,81,125));
  oval(a,v,120,815,780,300,rgb(90,105,140));oval(a,v,1200,800,850,290,rgb(107,119,150));
  oval(a,v,620,830,950,250,rgb(69,89,121));
  for(int i=0;i<10;i++){int x=i*145-20;box(a,v,x,585,10,130,rgb(57,76,106));oval(a,v,x+5,590,35,85,rgb(63,84,113));}
 }
 SDL_RenderSetClipRect(a->renderer,clipped?&old:NULL);
}
