#include "game.h"
#include <assert.h>
int main(){
 assert(phase(0)==Night && phase(7)==Dawn && phase(10)==Day);
 assert(phase(25)==Sunset && phase(30)==Meteors && phase(40)==Night);
 assert(phase(50)==Day);
 Game g; reset(&g);
 for(int i=0;i<500;i++)if(!step(&g,1./120))break;
 assert(g.score==0 && g.rocks[0].x>40 && g.rocks[0].x<57);
 reset(&g);
 for(int i=0;i<120000;i++){
 double s=151+g.distance*.013;if(s>305)s=305;
 for(int j=0;j<g.count;j++)if(g.rocks[j].x>57 && g.rocks[j].x<52+s*.30 && !g.y)g.buffer=.08;
 assert(step(&g,1./120));assert(g.y<14.2);
 if(i>10)assert(g.rocks[g.count-1].x>=1085);
 }
 assert(g.score>800);
}
