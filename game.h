enum Phase { Night, Dawn, Day, Sunset, Meteors };
static enum Phase phase(int score){
 int n=score%40;
 return n<7?Night:n<10?Dawn:n<25?Day:n<30?Sunset:Meteors;
}
#include <stdlib.h>
typedef struct { double x; int h,air; } Rock;
typedef struct {
 double fade;
 double distance,y,v,buffer,slide;
 Rock rocks[12];
 int count,score;
} Game;
static void reset(Game *g){
 *g=(Game){.fade=1,.rocks={{270,7},{450,8},{653,6,1},{816,9},{997,7},{1190,8,1}},.count=6};
}
static void duck(Game *g){
 if(g->y==0){g->slide=.65;g->buffer=0;}
}
static double blend(const Game *g){
 double t=g->fade;
 return t*t*(3-2*t);
}
static int step(Game *g,double dt){
 if(g->fade<1){
  g->fade+=dt/2;
  if(g->fade>1)g->fade=1;
 }
 double speed=151+g->distance*.013;
 if(speed>305)speed=305;
 if(g->buffer>0 && g->y==0){g->v=95;g->slide=0;}
 if(g->slide>0)g->slide-=dt;
 g->buffer-=dt;
 g->y+=g->v*dt-160*dt*dt;
 g->v-=320*dt;
 if(g->y<=0)g->y=g->v=0;
 g->distance+=speed*dt;
 for(int i=0;i<g->count;i++){
  Rock *r=g->rocks+i;
  double prev=r->x;
  r->x-=speed*dt;
  int clear=r->air?29:40;
  if(r->x<(r->air?59:57) && r->x>clear){
   if(r->air ? (g->slide<=0 || g->y>0) : g->y+1<r->h)return 0;
  }
  if(r->x<=clear && prev>clear){
   g->score++;
   if(phase(g->score)!=phase(g->score-1))g->fade=0;
  }
 }
 if(g->rocks[0].x < -20){
  --g->count;
  for(int i=0;i<g->count;i++)g->rocks[i]=g->rocks[i+1];
 }
 double last=g->rocks[g->count-1].x;
 if(last<1100 && g->count<12)
  g->rocks[g->count++]=(Rock){last+speed*(.94+(rand()%55)*.01),6+rand()%4,rand()%3==0};
 return 1;
}

