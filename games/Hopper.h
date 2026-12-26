static void hopperInit(void) {
  s.y = 15;
  s.v = 22;
  for (int i = 0; i < 5; i++)
    s.a[i] = (Object){155 + i * 114, 10 + rand() % 11};
}
static void flap(enum Action a, double x, double y) {
  if (a == Tap || a == Up || a == Fire)
    s.v = 34;
}
static double gap(void) { return 9 - fmin(2, s.score * .12); }
static void fly(double d) {
  s.v -= 98 * d;
  s.y += s.v * d;
  if (s.y < 3 || s.y > 27)
    s.mode = Lost;
  for (int i = 0; i < 5; i++) {
    Object *p = s.a + i;
    p->x -= d * (105 + fmin(90, s.score * 4));
    if (fabs(p->x - 48) < 10 && fabs(s.y - p->y) > gap() - 3)
      s.mode = Lost;
    if (p->x <= 38 && !p->kind) {
      s.score++;
      p->kind = 1;
    }
    if (p->x < -8)
      *p = (Object){p->x + 570, 10 + rand() % 11};
  }
}
static void skyDraw(double w) {
  for (int i = 0; i < 5; i++) {
    Object p = s.a[i];
    double h = p.y - gap(), t = p.y + gap();
    box(p.x - 5, 0, 10, h, 0x3979ad);
    box(p.x - 5, t, 10, 30 - t, 0x3979ad);
    box(p.x - 7, h - 2, 14, 2, 0x8dfcff);
    box(p.x - 7, t, 14, 2, 0x8dfcff);
  }
  sprite(active->icon, 44, s.y - 3, 1, active->color);
  box(42, s.y + (s.v > 0 ? 1 : -1), 5, 2, 0xffffff);
}
static const Title hopper = {"Sky Hopper",
                             "hopper",
                             "Tap / Space  flap     Fly through the ice gates",
                             0xffcc51,
                             0x1c36fe7f3c18,
                             hopperInit,
                             fly,
                             flap,
                             skyDraw};
