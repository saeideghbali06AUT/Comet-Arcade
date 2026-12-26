static double lifetime(void) { return fmax(.65, 2.2 - s.score * .065); }
static void spawnTarget(void) {
  s.x = 35 + rand() % 430;
  s.y = 15;
  s.clock = lifetime();
  s.v = (rand() % 2 ? 1 : -1) * (68 + fmin(120, 5 * s.score));
}
static void sight(enum Action a, double *x) {
  if (a == Left || a == Right)
    s.target = clamp(s.target + (a == Right ? 25 : -25), 0, 500);
  if (a == Fire)
    *x = s.target;
}
static void rushInit(void) {
  s.target = 250;
  spawnTarget();
}
static void rushInput(enum Action a, double x, double y) {
  sight(a, &x);
  if ((a == Tap || a == Fire) && fabs(x - s.x) < 23) {
    s.score++;
    spawnTarget();
  }
}
static void expire(double d, void (*spawn)(void)) {
  s.clock -= d;
  if (s.clock <= 0) {
    if (!--s.lives)
      s.mode = Lost;
    else
      spawn();
  }
}
static void chase(double d) {
  s.x += s.v * d;
  if (s.x < 22 || s.x > 478) {
    s.v = -s.v;
    s.x = clamp(s.x, 22, 478);
  }
  expire(d, spawnTarget);
}
static void countdown(void) {
  box(0, 0, 500 * s.clock / lifetime(), 1, active->color);
  for (int i = 0; i < s.lives; i++)
    box(3 + 7 * i, 25, 5, 4, 0xff506a);
  box(s.target - 2, 1, 4, 4, 0xffffff);
}
static void rings(double w) {
  for (int i = 0; i < 4; i++)
    box(s.x - 22 + i * 5, 4 + i * 3, 44 - 10 * i, 22 - 6 * i,
        i % 2 ? 0xffebcf : active->color);
  countdown();
}
static const Title rush = {
    "Target Rush",
    "target",
    "Tap moving rings or aim with ← → and fire with Space    3 misses",
    0xff536d,
    0x3c4299a5a599423c,
    rushInit,
    chase,
    rushInput,
    rings};
