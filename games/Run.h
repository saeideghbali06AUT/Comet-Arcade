#if defined(__OBJC__) && !defined(HEADLESS)
static void scene(double w) {
  Game game = s.run;
  int state = s.mode;
  if (w < 1)
    return;
  enum Phase p = phase(game.score), q = (p + 4) % 5;
  double t = blend(&game);
  double night =
      (q == Night || q == Meteors) * (1 - t) + (p == Night || p == Meteors) * t;
  double shower = (q == Meteors) * (1 - t) + (p == Meteors) * t;
  double daylight = (q == Day) * (1 - t) + (p == Day) * t;
  static const int sky[] = {0x10142e, 0x93669b, 0x48acf0, 0x7a4279, 0x191339};
  static const int horizon[] = {0x26204d, 0xffac79, 0x9ce8f9, 0xff8468,
                                0x342461};
  static const int ridge[] = {0x393365, 0x604675, 0x317a95, 0x633665, 0x453072};
  int span = (int)w + 48;
  int top = mixRGB(sky[q], sky[p], t), low = mixRGB(horizon[q], horizon[p], t);
  int hills = mixRGB(ridge[q], ridge[p], t);
  box(0, 0, w, 30, top);
  box(0, 0, w, 15, low);
  if (night > 0) {
    for (int i = 0; i < w / 14; i++) {
      int x = (i * 137 + span - (int)(game.distance * .08) % span) % span;
      int y = 10 + i * 17 % 19;
      box(x, y, 1, 1,
          mixRGB(y < 15 ? low : top, i % 3 ? 0x928aca : 0xffdbae, night));
    }
    pill(w * .48, 15, 13, 13, 6.5, mixRGB(top, 0xffedbe, night));
    pill(w * .48 + 4, 18, 11, 11, 5.5, top);
  }
  if (shower > 0)
    for (int i = 0; i < 4; i++) {
      int offset = ((int)(game.distance * .72) + i * span / 4) % span;
      int x = span - offset - 25, y = 26 - offset % 165 / 14;
      box(x + 8, y + 2, 9, 1, mixRGB(top, 0x9365ba, shower));
      box(x + 3, y + 1, 7, 1, mixRGB(top, 0xff988c, shower));
      box(x, y, 3, 2, mixRGB(top, 0xfff5cb, shower));
    }
  if (night < 1) {
    pill(w * .68, 4 + 7 * daylight - 22 * night, 17, 17, 8, 0xffef91);
    int c = mixRGB(mixRGB(0xffc597, 0xe6fafc, daylight), top, night);
    for (int i = 0; i < w / 135 + 1; i++) {
      int x = (i * 151 + span - (int)(game.distance * .14) % span) % span - 40;
      int y = 17 + i * 7 % 8;
      box(x, y, 30, 2, c);
      box(x + 6, y + 2, 15, 2, c);
      box(x + 10, y + 4, 7, 1, c);
    }
  }
  for (int i = -1; i < w / 32 + 2; i++) {
    double x = i * 32 - (int)(game.distance * .23) % 32;
    for (int j = 0; j < 6; j++)
      box(x + j * 3, 2, 34 - j * 6, 2 + j, hills);
  }
  box(0, 0, w, 3, 0x204657);
  box(0, 2, w, 1, 0x62edda);
  for (int i = 0; i < w + 25; i += 25)
    box(i - (int)game.distance % 25, 0, 7, 1, 0x54a6b1);
  for (int i = 0; i < game.count; i++) {
    Rock r = game.rocks[i];
    int x = r.x;
    if (x > w || x < -20)
      continue;
    if (r.air) {
      box(x, 14, 18, 6, 0x281738);
      box(x + 1, 15, 16, 4, 0xff4291);
      box(x + 3, 13, 12, 2, 0xffb444);
      box(x + 6, 12, 6, 1, 0xfff1a6);
      for (int k = 0; k < 4; k++)
        box(x + 3 + k * 2, 18 - k, 2, 2, 0x401835);
      for (int k = 0; k < 4; k++)
        box(x + 13 - k * 2, 18 - k, 2, 2, 0x401835);
      int wing = 20 + (int)(game.distance / 12) % 2;
      box(x - 2, wing, 8, 1, 0xffde92);
      box(x + 12, wing, 8, 1, 0xffde92);
      continue;
    }
    box(x, 3, 8, 3, 0xe04b72);
    box(x + 1, 5, 4, r.h - 2, 0xff7863);
    box(x + 2, 3 + r.h - 1, 2, 2, 0xffdf90);
    box(x + 6, 5, 2, r.h - 4, 0xffbd76);
  }
  int x = 42, y = 3 + (int)game.y,
      f = game.y ? 1 : ((int)(game.distance / 14) % 2);
  int mint = 0x58f4c5;
  if (game.slide > 0) {
    box(x - 4, y + 2, 21, 3, mint);
    box(x + 10, y + 2, 10, 5, mint);
    box(x + 15, y + 4, 2, 2, 0x10142e);
    box(x + 3, y, 13, 2, 0xfaffce);
    box(x - 6, y + 5, 16, 2, 0xff6479);
    box(x - 12, y, 8, 1, 0xffedcd);
  } else {
    box(x + 5, y, 3, 3 + f, mint);
    box(x + 11, y + 1 - f, 3, 3, mint);
    box(x + 3, y + 2, 11, 5, mint);
    box(x + 8, y + 4, 7, 6, mint);
    box(x, y + 5, 4, 3, mint);
    box(x - 2, y + 7, 3, 2, mint);
    box(x + 9, y + 7, 10, 5, mint);
    box(x + 11, y + 12, 5, 1, mint);
    box(x + 14, y + 10, 2, 2, 0x10142e);
    box(x + 16, y + 7, 3, 1, 0x207477);
    box(x + 7, y + 2, 6, 2, 0xfaffce);
    box(x + 5, y + 6, 10, 2, 0xff6479);
    box(x - 4, y + 8, 10, 2, 0xff6479);
  }
  if (state != 1) {
    pill(w / 2 - 49, 6, 98, 19, 9, 0x181832);
    label(state == 0   ? @"Tap to run"
          : state == 2 ? @"Resume"
                       : @"Try again",
          w / 2, 15.5, 11, 0xffedcd);
  }
  pill(w - 62, 5, 59, 21, 6, 0x10142e);
  label([NSString stringWithFormat:@"%05d", game.score], w - 32, 15, 13,
        0x99ffe2);
}
#else
static void scene(double w) {}
#endif
static void runInit(void) { reset(&s.run); }
static void runUpdate(double dt) {
  if (!step(&s.run, dt))
    s.mode = Lost;
  s.score = s.run.score;
}
static void runInput(enum Action a, double x, double y) {
  if (a == Down || (a == Tap && x < 250))
    duck(&s.run);
  else if (a == Up || a == Fire || a == Tap)
    s.run.buffer = .09;
}
static const Title run = {"Comet Run",
                          "best",
                          "Left half / ↓  slide     Right half / Space  jump",
                          0x58f4c5,
                          0x0f0d0f9e7c3814,
                          runInit,
                          runUpdate,
                          runInput,
                          scene};
