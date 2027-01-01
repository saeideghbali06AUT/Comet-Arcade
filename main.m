#import <Cocoa/Cocoa.h>
#include <time.h>
static NSTimer *timer;
static double stamp;
static NSWindow *window;
static NSView *screen, *strip;
static double now(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec + t.tv_nsec * 1e-9;
}
#include "Scores.h"
#include "Engine.h"
#include "Drawing.h"
#include "Catalog.h"
#include "Launcher.h"
#include "Desktop.h"
#include "Input.h"
static void refresh(void) {
  screen.needsDisplay = YES;
  strip.needsDisplay = YES;
}
// Animate only the first half second after a launcher interaction.
static unsigned generation;
static void animateMenu(unsigned token, int frame) {
  if (active || !motion || token != generation || !window.isKeyWindow)
    return;
  menuPhase = frame * 3.14159265 / 9;
  refresh();
  if (frame < 18)
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, NSEC_PER_SEC / 30),
                   dispatch_get_main_queue(), ^{
                     animateMenu(token, frame + 1);
                   });
}
@interface Runner : NSView
@end
@implementation Runner
- (BOOL)acceptsFirstResponder {
  return YES;
}
- (NSSize)intrinsicContentSize {
  return self == strip ? NSMakeSize(1085, 30) : NSMakeSize(960, 560);
}
- (void)drawRect:(NSRect)dirty {
  if (self == strip) {
    NSAffineTransform *matrix = [NSAffineTransform transform];
    [matrix scaleXBy:self.bounds.size.width / barWidth() yBy:1];
    [matrix concat];
    drawBar(barWidth());
  } else
    desktop(dirty);
}
- (void)sync {
  if (s.mode == Playing && !timer) {
    stamp = now();
    timer = [NSTimer timerWithTimeInterval:1. / 60
                                    target:screen
                                  selector:@selector(tick:)
                                  userInfo:nil
                                   repeats:YES];
    [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
  } else if (s.mode != Playing) {
    [timer invalidate];
    timer = nil;
  }
  if (!active)
    animateMenu(++generation, 0);
  refresh();
}
- (void)tick:(NSTimer *)sender {
  static int lastBest;
  double t = now();
  advance(fmin(.1, t - stamp));
  stamp = t;
  if (s.mode != Playing || best != lastBest) {
    lastBest = best;
    [self sync];
  } else {
    [screen setNeedsDisplayInRect:rect(40, 159, 880, 51)];
    strip.needsDisplay = YES;
  }
}
- (void)touch:(NSEvent *)e phase:(NSTouchPhase)phase {
  NSTouch *touch = [[e touchesMatchingPhase:phase inView:self] anyObject];
  if (!touch || touch.type != NSTouchTypeDirect)
    return;
  NSPoint p = [touch locationInView:self];
  if (self.bounds.size.width <= 0)
    return;
  barInput(p.x * barWidth() / self.bounds.size.width, p.y, barWidth(),
           phase == NSTouchPhaseMoved);
  [self sync];
}
- (void)touchesBeganWithEvent:(NSEvent *)e {
  [self touch:e phase:NSTouchPhaseBegan];
}
- (void)touchesMovedWithEvent:(NSEvent *)e {
  [self touch:e phase:NSTouchPhaseMoved];
}
- (void)mouseDown:(NSEvent *)e {
  if (self == screen) {
    mouse([self convertPoint:e.locationInWindow fromView:nil], false);
    [self sync];
  }
}
- (void)mouseDragged:(NSEvent *)e {
  if (self == screen) {
    mouse([self convertPoint:e.locationInWindow fromView:nil], true);
    [self sync];
  }
}
- (void)keyDown:(NSEvent *)e {
  keyboard(e);
  [self sync];
}
@end
@interface Controller
    : NSObject <NSWindowDelegate, NSApplicationDelegate, NSTouchBarDelegate>
@end
@implementation Controller
#include "TouchBar.h"
- (void)windowDidBecomeKey:(NSNotification *)n {
  if (!active)
    animateMenu(++generation, 0);
}
- (void)windowDidResignKey:(NSNotification *)n {
  pauseGame();
  [(Runner *)screen sync];
}
- (void)applicationWillResignActive:(NSNotification *)n {
  [self windowDidResignKey:n];
}
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)a {
  return YES;
}
- (void)applicationDidFinishLaunching:(NSNotification *)n {
  srand((unsigned)time(NULL));
  motion = ![NSUserDefaults.standardUserDefaults boolForKey:@"still"];
  window = [[NSWindow alloc] initWithContentRect:rect(0, 0, 960, 560)
                                       styleMask:7
                                         backing:2
                                           defer:NO];
  window.delegate = self;
  window.title = @"Comet Arcade";
  screen = [[Runner alloc] initWithFrame:rect(0, 0, 960, 560)];
  window.contentView = screen;
  NSTouchBar *bar = [NSTouchBar new];
  bar.delegate = self;
  bar.defaultItemIdentifiers = @[ @"run.comet.track" ];
  bar.principalItemIdentifier = @"run.comet.track";
  window.touchBar = bar;
  [window center];
  [window makeKeyAndOrderFront:nil];
  [window makeFirstResponder:screen];
  [NSApp activateIgnoringOtherApps:YES];
}
@end
static Controller *controller;
int main(void) {
  @autoreleasepool {
    NSApplication *app = [NSApplication sharedApplication];
    [app setActivationPolicy:0];
    NSMenu *menu = [NSMenu new], *sub = [NSMenu new];
    [[menu addItemWithTitle:@"Comet Arcade" action:0
              keyEquivalent:@""] setSubmenu:sub];
    [sub addItemWithTitle:@"Quit Comet Arcade"
                   action:@selector(terminate:)
            keyEquivalent:@"q"];
    [app setMainMenu:menu];
    controller = [Controller new];
    [app setDelegate:(id)controller];
    [app run];
  }
  return 0;
}
