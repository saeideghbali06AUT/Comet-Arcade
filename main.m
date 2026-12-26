#ifdef CROSS
#import "API.h"
#else
#import <Cocoa/Cocoa.h>
#endif
#include <time.h>
#include "Scores.h"
#include "Engine.h"
#include "Drawing.h"
#include "games/Run.h"
#define game s.run
#define state s.mode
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
