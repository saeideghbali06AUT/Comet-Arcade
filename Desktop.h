static double barWidth(void) {
  return strip.bounds.size.width > 0 ? fmax(360, strip.bounds.size.width) : 700;
}
static void drawBar(double w) {
  if (!active) {
    launcher(w);
    return;
  }
  double field = w - 102;
  box(0, 0, w, 30, 0x0c1024);
  [NSGraphicsContext saveGraphicsState];
  NSRectClip(rect(0, 0, field, 30));
  if (active == &run)
    scene(field);
  else {
    field -= 46;
    [NSGraphicsContext saveGraphicsState];
    NSRectClip(rect(0, 0, field, 30));
    NSAffineTransform *t = [NSAffineTransform transform];
    [t scaleXBy:field / 500 yBy:1];
    [t concat];
    for (int i = 0; i < 38; i++)
      box(i * 157 % 500, i * 17 % 30, 1, 1, 0x383757);
    active->render(500);
    if (active == &serpent) {
      for (int i = 0; i < 4; i++)
        label(@[ @"←", @"↓", @"↑", @"→" ][i], 62 + i * 125, 15, 13, 0x70799d);
    }
    [NSGraphicsContext restoreGraphicsState];
    label([NSString stringWithFormat:@"%04d", s.score], field + 23, 15, 11,
          active->color);
    if (s.mode != Playing) {
      pill(field / 2 - 58, 4, 116, 22, 5, 0x292749);
      label(s.mode == Paused ? @"▶  Resume" : @"Game over · Retry", field / 2,
            15, 11, 0xffffff);
    }
  }
  [NSGraphicsContext restoreGraphicsState];
  for (int i = 0; i < 3; i++) {
    double x = w - 102 + 34 * i;
    pill(x + 1, 1, 32, 28, 5, 0x282945);
    label(@[ @"▦", s.mode == Playing ? @"Ⅱ" : @"▶", @"↻" ][i], x + 17, 15, 16,
          0xffffff);
  }
}
static NSRect tile(int i) {
  return rect(30 + i % 5 * 181, 365 - i / 5 * 91, 174, 82);
}
static void liveStrip(void) {
  box(40, 159, 880, 51, 0x03040b);
  [NSGraphicsContext saveGraphicsState];
  NSAffineTransform *m = [NSAffineTransform transform];
  [m translateXBy:40 yBy:159];
  [m scaleXBy:880 / barWidth() yBy:51. / 30];
  [m concat];
  drawBar(barWidth());
  [NSGraphicsContext restoreGraphicsState];
}
static void desktop(NSRect dirty) {
  if (NSEqualRects(NSIntersectionRect(dirty, rect(40, 159, 880, 51)), dirty)) {
    liveStrip();
    return;
  }
  box(0, 0, 960, 560, 0x0b0d1e);
  sprite(run.icon, 33, 485, 5, run.color);
  label(@"C O M E T    A R C A D E", 245, 505, 24, 0xfaffec);
  label(@"01 — 10    /    GAME LIBRARY", 806, 505, 13, 0x9097c3);
  for (int i = 0; i < Count; i++) {
    NSRect r = tile(i);
    double x = r.origin.x, y = r.origin.y;
    const Title *t = titles[i];
    pill(x, y, 174, 82, 9, i == selection ? t->color : 0x313350);
    pill(x + 2, y + 2, 170, 78, 7, i == selection ? 0x262943 : 0x171a30);
    sprite(t->icon, x + 10, y + 29, 3, t->color);
    label(@(t->name), x + 101, y + 51, 14, 0xffffff);
    label([NSString stringWithFormat:@"HI  %05d", readScore(t->key)], x + 101,
          y + 28, 12, t->color);
  }
  const Title *t = titles[selection];
  label(active ? @(active->name) : @"Touch Bar launcher", 132, 240, 17,
        t->color);
  label(@(t->help), 573, 240, 14, 0xc0c4e8);
  pill(30, 147, 898, 75, 12, 0x303452);
  pill(32, 149, 894, 71, 10, 0x03040b);
  liveStrip();
  label(@"← →  Select      Return  Play      P  Pause      R  Restart      M  "
        @"Library      ⌘Q  Quit",
        480, 108, 14, 0xadb3da);
  box(30, 81, 898, 1, 0x30334e);
  pill(30, 22, 232, 40, 8, 0x222640);
  label(motion ? @"A    Icon motion   ON" : @"A    Icon motion   OFF", 146, 42,
        14, run.color);
  label(@"Click a game to play   /   Click or drag inside the live strip", 623,
        42, 14, 0x989fcb);
}
