static void dashInit(void) {
  int beats[] = {2, 3, 5, 6, 8, 10, 11, 12};
  for (int i = 0; i < 8; i++)
    s.a[i].x = 50 + beats[i] * 112;
}
static void leap(enum Action a, double x, double y) {
  if ((a == Tap || a == Fire || a == Up) && s.y == 0)
    s.v = 120;
}
static double tempo(void) { return 148 + fmin(66, s.score * 3); }
static void dashStep(double d) {
  double dist = d * tempo();
  s.clock = fmod(s.clock + dist, 112);
  s.v -= 500 * d;
  s.y += s.v * d;
  if (s.y <= 0)
    s.y = s.v = 0;
  for (int i = 0; i < 8; i++) {
    Object *b = s.a + i;
    b->x -= dist;
    if (fabs(b->x - 50) < 9 && s.y < 7)
      s.mode = Lost;
    if (b->x <= 41 && !b->kind) {
      s.score++;
      b->kind = 1;
    }
    if (b->x < -10)
      *b = (Object){b->x + 1344};
  }
}
static void pulse(double w) {
  int c = s.clock < 19 ? 0xffffff : active->color;
  for (int i = 0; i < 6; i++)
    box(50 + i * 112 - s.clock, 0, 2, 30, 0x442859);
  box(0, 1, 500, 2, c);
  for (int i = 0; i < 8; i++)
    for (int j = 0; j < 4; j++)
      box(s.a[i].x - 5 + j, 3 + j * 2, 10 - j * 2, 2, 0xff4973);
  sprite(active->icon, 46, 3 + s.y, 1, c);
}
static const Title dash = {
    "Rhythm Dash",
    "pulse",
    "Tap / Space  jump ahead of each pulse     Clear the red spikes",
    0xdd88ff,
    0x183c7eff7e3c18,
    dashInit,
    dashStep,
    leap,
    pulse};
