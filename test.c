#include "game.h"
#include <assert.h>
int main(){
 assert(phase(0)==Night && phase(7)==Dawn && phase(10)==Day);
 assert(phase(25)==Sunset && phase(30)==Meteors && phase(40)==Night);
 assert(phase(50)==Day);
 Game g; reset(&g);
 g.rocks[0]=(Rock){58,6,1};
 assert(!step(&g,.008));
 g.y=14;assert(!step(&g,.008));
 g.y=0;duck(&g);
 for(int i=0;i<90;i++)assert(step(&g,.008));
 assert(g.score==1 && g.slide<=0);
 reset(&g);duck(&g);g.rocks[0].x=58;
 assert(!step(&g,.008));
 reset(&g);
 for(int i=0;i<500;i++)if(!step(&g,1./120))break;
 assert(g.score==0 && g.rocks[0].x>40 && g.rocks[0].x<57);
 reset(&g);
 for(int i=0;i<120000;i++){
  double before=blend(&g); enum Phase old=phase(g.score);
 double s=151+g.distance*.013;if(s>305)s=305;
 for(int j=0;j<g.count;j++)if(g.rocks[j].x>57 && g.rocks[j].x<52+s*.30 && !g.y && g.slide<=0){
   if(g.rocks[j].air)duck(&g);else g.buffer=.08;
  }
 assert(step(&g,1./120));assert(g.y<14.2);
  if(old!=phase(g.score))assert(before==1 && blend(&g)==0);
  else assert(blend(&g)>=before && blend(&g)-before<.007);
 if(i>10)assert(g.rocks[g.count-1].x>=1085);
 }
 assert(g.score>800);
}
