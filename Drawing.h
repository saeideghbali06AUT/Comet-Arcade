static NSRect rect(double x, double y, double w, double h) {
  return (NSRect){{x, y}, {w, h}};
}
static NSColor *ink(int c) {
  static NSColor *palette[64];
  static int keys[64];
  int i = (c ^ (c >> 8)) & 63;
  if (palette[i] && keys[i] == c)
    return palette[i];
  keys[i] = c;
  return palette[i] = [NSColor colorWithSRGBRed:(c >> 16) / 255.
                                          green:((c >> 8) & 255) / 255.
                                           blue:(c & 255) / 255.
                                          alpha:1];
}
static void box(double x, double y, double w, double h, int c) {
  [ink(c) setFill];
  [NSBezierPath fillRect:rect(x, y, w, h)];
}
static void pill(double x, double y, double w, double h, double r, int c) {
  [ink(c) setFill];
  [[NSBezierPath bezierPathWithRoundedRect:rect(x, y, w, h) xRadius:r
                                   yRadius:r] fill];
}
static void label(NSString *str, double x, double y, double size, int c) {
  NSDictionary *a = @{
    @"NSFont" : [NSFont monospacedDigitSystemFontOfSize:size weight:.55],
    @"NSColor" : ink(c)
  };
  NSSize s = [str sizeWithAttributes:a];
  [str drawAtPoint:(NSPoint){x - s.width / 2, y - s.height / 2}
      withAttributes:a];
}
static int mixRGB(int a, int b, double t) {
  int color = 0;
  for (int k = 0; k <= 16; k += 8) {
    int u = (a >> k) & 255, v = (b >> k) & 255;
    color |= (int)(u + (v - u) * t + .5) << k;
  }
  return color;
}
static void sprite(unsigned long long bits, double x, double y, double scale,
                   int color) {
  for (int i = 0; i < 64; i++)
    if ((bits >> i) & 1)
      box(x + (7 - i % 8) * scale, y + i / 8 * scale, scale, scale, color);
}
