static void pop(void) {
  int hole;
  do {
    hole = 25 + 50 * (rand() % 10);
  } while (hole == s.x);
  s.x = hole;
  s.clock = lifetime();
  s.y = 0;
}
static void moleInit(void) {
  s.target = 225;
  pop();
}
static void whack(enum Action a, double x, double y) {
  sight(a, &x);
  if (a == Tap || a == Fire) {
    if (fabs(x - s.x) < 25) {
      s.score++;
      pop();
    } else if (!--s.lives)
      s.mode = Lost;
  }
}
static void burrow(double d) {
  s.y = fmin(10, s.y + d * 90);
  expire(d, pop);
}
static void holes(double w) {
  for (int i = 0; i < 10; i++)
    box(50 * i + 7, 5, 36, 5, 0x603d41);
  sprite(active->icon, s.x - 12, s.y - 6, 3, active->color);
  box(s.x - 8, s.y + 5, 3, 3, 0x171328);
  box(s.x + 5, s.y + 5, 3, 3, 0x171328);
  box(s.x - 4, s.y + 1, 8, 4, 0xff88aa);
  box(s.x - 18, 4, 36, 4, 0x987050);
  countdown();
}
static const Title mayhem = {
    "Mole Mayhem",
    "mole",
    "Tap the mole or aim with ← → and press Space    3 misses",
    0xf3bd86,
    0x427effffff7e3c,
    moleInit,
    burrow,
    whack,
    holes};
