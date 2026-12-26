#ifdef CROSS
#import "API.h"
#else
#import <Cocoa/Cocoa.h>
#endif
#include <time.h>
#include "game.h"
static Game game;
static int state,best; // ready, running, paused, hit
static NSTimer *timer;
static double stamp;
static NSWindow *window;
static NSView *screen,*strip;
static NSRect rect(double x,double y,double w,double h){return (NSRect){{x,y},{w,h}};}
static NSColor *ink(int c){
 static NSColor *palette[64]; static int keys[64]; int i=(c^(c>>8))&63;
 if(palette[i] && keys[i]==c)return palette[i]; keys[i]=c;
 return palette[i]=[NSColor colorWithSRGBRed:(c>>16)/255. green:((c>>8)&255)/255. blue:(c&255)/255. alpha:1];
}
static void box(double x,double y,double w,double h,int c){
 [ink(c) setFill]; [NSBezierPath fillRect:rect(x,y,w,h)];
}
static void pill(double x,double y,double w,double h,double r,int c){
 [ink(c) setFill]; [[NSBezierPath bezierPathWithRoundedRect:rect(x,y,w,h) xRadius:r yRadius:r] fill];
}
static void label(NSString *str,double x,double y,double size,int c){
 NSDictionary *a=@{@"NSFont":[NSFont monospacedDigitSystemFontOfSize:size weight:.55],@"NSColor":ink(c)};
 NSSize s=[str sizeWithAttributes:a];
 [str drawAtPoint:(NSPoint){x-s.width/2,y-s.height/2} withAttributes:a];
}
static int mixRGB(int a,int b,double t){
 int color=0;
 for(int k=0;k<=16;k+=8){
  int u=(a>>k)&255,v=(b>>k)&255;
  color|=(int)(u+(v-u)*t+.5)<<k;
 }
 return color;
}
static void scene(double w){
 if(w<1)return;
 enum Phase p=phase(game.score),q=(p+4)%5;
 double t=blend(&game);
 double night=(q==Night||q==Meteors)*(1-t)+(p==Night||p==Meteors)*t;
 double shower=(q==Meteors)*(1-t)+(p==Meteors)*t;
 double daylight=(q==Day)*(1-t)+(p==Day)*t;
 static const int sky[]={0x10142e,0x93669b,0x48acf0,0x7a4279,0x191339};
 static const int horizon[]={0x26204d,0xffac79,0x9ce8f9,0xff8468,0x342461};
 static const int ridge[]={0x393365,0x604675,0x317a95,0x633665,0x453072};
 int span=(int)w+48;
 int top=mixRGB(sky[q],sky[p],t),low=mixRGB(horizon[q],horizon[p],t);
 int hills=mixRGB(ridge[q],ridge[p],t);
 box(0,0,w,30,top);box(0,0,w,15,low);
 if(night>0){
  for(int i=0;i<w/14;i++){
   int x=(i*137+span-(int)(game.distance*.08)%span)%span;
   int y=10+i*17%19;
   box(x,y,1,1,mixRGB(y<15?low:top,i%3?0x928aca:0xffdbae,night));
  }
  pill(w*.48,15,13,13,6.5,mixRGB(top,0xffedbe,night));
  pill(w*.48+4,18,11,11,5.5,top);
 }
 if(shower>0)for(int i=0;i<4;i++){
  int offset=((int)(game.distance*.72)+i*span/4)%span;
  int x=span-offset-25,y=26-offset%165/14;
  box(x+8,y+2,9,1,mixRGB(top,0x9365ba,shower));
  box(x+3,y+1,7,1,mixRGB(top,0xff988c,shower));
  box(x,y,3,2,mixRGB(top,0xfff5cb,shower));
 }
 if(night<1){
  pill(w*.68,4+7*daylight-22*night,17,17,8,0xffef91);
  int c=mixRGB(mixRGB(0xffc597,0xe6fafc,daylight),top,night);
  for(int i=0;i<w/135+1;i++){
   int x=(i*151+span-(int)(game.distance*.14)%span)%span-40;
   int y=17+i*7%8;
   box(x,y,30,2,c);box(x+6,y+2,15,2,c);box(x+10,y+4,7,1,c);
  }
 }
 for(int i=-1;i<w/32+2;i++){
  double x=i*32-(int)(game.distance*.23)%32;
  for(int j=0;j<6;j++) box(x+j*3,2,34-j*6,2+j,hills);
 }
 box(0,0,w,3,0x204657);box(0,2,w,1,0x62edda);
 for(int i=0;i<w+25;i+=25)box(i-(int)game.distance%25,0,7,1,0x54a6b1);
 for(int i=0;i<game.count;i++){
  Rock r=game.rocks[i]; int x=r.x;
  if(x>w || x < -20)continue;
  if(r.air){
   box(x,14,18,6,0x281738);box(x+1,15,16,4,0xff4291);
   box(x+3,13,12,2,0xffb444);box(x+6,12,6,1,0xfff1a6);
   for(int k=0;k<4;k++)box(x+3+k*2,18-k,2,2,0x401835);
   for(int k=0;k<4;k++)box(x+13-k*2,18-k,2,2,0x401835);
   int wing=20+(int)(game.distance/12)%2;
   box(x-2,wing,8,1,0xffde92);box(x+12,wing,8,1,0xffde92);
   continue;
  }
  box(x,3,8,3,0xe04b72);
  box(x+1,5,4,r.h-2,0xff7863);box(x+2,3+r.h-1,2,2,0xffdf90);
  box(x+6,5,2,r.h-4,0xffbd76);
 }
 int x=42,y=3+(int)game.y,f=game.y?1:((int)(game.distance/14)%2);
 int mint=0x58f4c5;
 if(game.slide>0){
  box(x-4,y+2,21,3,mint);box(x+10,y+2,10,5,mint);
  box(x+15,y+4,2,2,0x10142e);box(x+3,y,13,2,0xfaffce);
  box(x-6,y+5,16,2,0xff6479);box(x-12,y,8,1,0xffedcd);
 }else{
 box(x+5,y,3,3+f,mint);box(x+11,y+1-f,3,3,mint);
 box(x+3,y+2,11,5,mint);box(x+8,y+4,7,6,mint);
 box(x,y+5,4,3,mint);box(x-2,y+7,3,2,mint);
 box(x+9,y+7,10,5,mint);box(x+11,y+12,5,1,mint);
 box(x+14,y+10,2,2,0x10142e);box(x+16,y+7,3,1,0x207477);
 box(x+7,y+2,6,2,0xfaffce);box(x+5,y+6,10,2,0xff6479);
 box(x-4,y+8,10,2,0xff6479);
 }
 if(state!=1){
  pill(w/2-49,6,98,19,9,0x181832);
  label(state==0?@"Tap to run":state==2?@"Resume":@"Try again",w/2,15.5,11,0xffedcd);
 }
 pill(w-62,5,59,21,6,0x10142e);
 label([NSString stringWithFormat:@"%05d",game.score],w-32,15,13,0x99ffe2);
}
@interface Runner:NSView
- (void)tap;
@end
static double now(void){
 struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
 return t.tv_sec+t.tv_nsec*1e-9;
}
static void refresh(void){
 [screen setNeedsDisplay:1];[strip setNeedsDisplay:1];
}
static void stop(int mode){
 [timer invalidate];timer=nil;state=mode;refresh();
}
@implementation Runner
- (BOOL)acceptsFirstResponder{return 1;}
- (NSSize)intrinsicContentSize{return (NSSize){1085,30};}
- (void)drawRect:(NSRect)dirty{
 double width=[self bounds].size.width;
 if(self==strip){scene(width);return;}
 box(0,0,width,212,0x0b0d20);
 label(@"C O M E T    /    R U N",130,169,18,0x76ffda);
 label([NSString stringWithFormat:@"BEST   %05d",best],width-99,169,14,0xffbc84);
 label(@"Left tap / ↓   Slide          Right tap / Space   Jump          P   Pause",width/2,40,14,0xc9c7ee);
 NSAffineTransform *t=[NSAffineTransform transform];
 [t translateXBy:0 yBy:76];[t scaleBy:2];[t concat];scene(width/2);
}
- (void)tick:(NSTimer*)sender{
 double t=now(),span=t-stamp;stamp=t;
 if(span>.1)span=.1;
 while(span>0){
  double dt=span>.008?.008:span;
  if(!step(&game,dt)){stop(3);return;}
  span-=dt;
 }
 if(game.score>best){
  best=game.score;
  [[NSUserDefaults standardUserDefaults] setInteger:best forKey:@"best"];
 }
 refresh();
}
- (void)tap{
 if(state==1){game.buffer=.09;return;}
 if(state!=2)reset(&game);
 state=1;stamp=now();
 timer=[NSTimer scheduledTimerWithTimeInterval:1./60 target:self selector:@selector(tick:) userInfo:nil repeats:1];
 refresh();
}
- (void)touchesBeganWithEvent:(NSEvent*)e{
 NSTouch *touch=[[e touchesMatchingPhase:1 inView:self] anyObject];
 if(state==1 && touch && [touch locationInView:self].x<[self bounds].size.width/2)
  duck(&game);
 else [self tap];
}
- (void)mouseDown:(NSEvent*)e{if(self!=strip)[self tap];}
- (void)keyDown:(NSEvent*)e{
 if([e isARepeat])return;
 switch([e keyCode]){
 case 125:if(state==1)duck(&game);break;
 case 49:case 126:[self tap];break;
 case 35:case 53:if(state==1)stop(2);else if(state==2)[self tap];break;
 default:[super keyDown:e];
 }
}
@end
@interface Controller:NSObject
@end
@implementation Controller
- (id)touchBar:(NSTouchBar*)bar makeItemForIdentifier:(NSString*)key{
 NSCustomTouchBarItem *item=[[NSCustomTouchBarItem alloc]initWithIdentifier:key];
 strip=[[Runner alloc]initWithFrame:rect(0,0,1085,30)];
 // Prefer the hardware width and let Auto Layout subtract system controls.
 [strip setAllowedTouchTypes:1];
 [strip setContentHuggingPriority:1 forOrientation:0];
 [strip setContentCompressionResistancePriority:250 forOrientation:0];
 [item setView:strip];return item;
}
- (void)windowDidResignKey:(id)n{if(state==1)stop(2);}
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(id)a{return 1;}
- (void)applicationDidFinishLaunching:(id)n{
 reset(&game);
 best=(int)[[NSUserDefaults standardUserDefaults] integerForKey:@"best"];
 window=[[NSWindow alloc]initWithContentRect:rect(0,0,840,212) styleMask:7 backing:2 defer:0];
 [window setDelegate:(id)self];[window setTitle:@"Comet Run"];
 screen=[[Runner alloc]initWithFrame:rect(0,0,840,212)];
 [window setContentView:screen];
 NSTouchBar *bar=[NSTouchBar new];
 [bar setDelegate:(id)self];
 [bar setDefaultItemIdentifiers:@[@"run.comet.track"]];
 [bar setPrincipalItemIdentifier:@"run.comet.track"];
 [window setTouchBar:bar];
 [window center];[window makeKeyAndOrderFront:nil];
 [window makeFirstResponder:screen];
 [[NSApplication sharedApplication] activateIgnoringOtherApps:1];
}
@end
static Controller *controller;
int main(void){@autoreleasepool{
 NSApplication *app=[NSApplication sharedApplication];
 [app setActivationPolicy:0];
 NSMenu *menu=[NSMenu new],*sub=[NSMenu new];
 [[menu addItemWithTitle:@"Comet Run" action:0 keyEquivalent:@""] setSubmenu:sub];
 [sub addItemWithTitle:@"Quit Comet Run" action:@selector(terminate:) keyEquivalent:@"q"];
 [app setMainMenu:menu];
 controller=[Controller new];[app setDelegate:(id)controller];[app run];
}return 0;}
