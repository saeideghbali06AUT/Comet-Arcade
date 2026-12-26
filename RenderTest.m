// Exercise the same AppKit drawing functions used by both live views.
#define main arcadeEntry
#import "main.m"
#undef main
#include <assert.h>
int main(void) {
  @autoreleasepool {
    [NSApplication sharedApplication];
    NSImage *canvas = [[NSImage alloc] initWithSize:NSMakeSize(960, 990)];
    [canvas lockFocus];
    box(0, 0, 960, 990, 0x0b0d1e);
    desktop(rect(0, 0, 960, 560));
    for (int i = 0; i < Count; i++) {
      selection = i;
      launch(titles[i]);
      advance(.09);
      [NSGraphicsContext saveGraphicsState];
      NSAffineTransform *t = [NSAffineTransform transform];
      [t translateXBy:30 yBy:945 - i * 39];
      [t concat];
      drawBar(900);
      [NSGraphicsContext restoreGraphicsState];
    }
    [canvas unlockFocus];
    NSBitmapImageRep *rep =
        [NSBitmapImageRep imageRepWithData:canvas.TIFFRepresentation];
    NSData *png = [rep representationUsingType:NSBitmapImageFileTypePNG
                                    properties:@{}];
    assert(png.length > 10000);
    assert([png writeToFile:@"dist/Preview.png" atomically:YES]);
  }
  return 0;
}
