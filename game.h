#include <stdlib.h>
typedef struct { double x; int h; } Rock;
typedef struct {
 double distance,y,v,buffer;
 Rock rocks[12];
 int count,score;
} Game;
static void reset(Game *g){
 *g=(Game){.rocks={{270,7},{450,8},{653,6},{816,9},{997,7},{1190,8}},.count=6};
}
static int step(Game *g,double dt){
 double speed=151+g->distance*.013;
 if(speed>305)speed=305;
 if(g->buffer>0 && g->y==0)g->v=95;
 g->buffer-=dt;
 g->y+=g->v*dt-160*dt*dt;
 g->v-=320*dt;
 if(g->y<=0)g->y=g->v=0;
 g->distance+=speed*dt;
 for(int i=0;i<g->count;i++){
  Rock *r=g->rocks+i;
  double prev=r->x;
  r->x-=speed*dt;
  if(r->x<57 && r->x+7>47 && g->y+1<r->h)return 0;
  if(prev>=40 && r->x<40)g->score++;
 }
 if(g->rocks[0].x < -12){
  --g->count;
  for(int i=0;i<g->count;i++)g->rocks[i]=g->rocks[i+1];
 }
 double last=g->rocks[g->count-1].x;
 if(last<1100 && g->count<12)
  g->rocks[g->count++]=(Rock){last+speed*(.94+(rand()%55)*.01),6+rand()%4};
 return 1;
}

enum Phase { Night, Dawn, Day, Sunset, Meteors };
static enum Phase phase(int score){
 int n=score%40;
 return n<7?Night:n<10?Dawn:n<25?Day:n<30?Sunset:Meteors;
}
