static void wave(void) {
  s.n = 3 + s.level % 5;
  for (int i = 0; i < s.n; i++)
    s.a[i] = (Object){310 + i * 44, 5 + 10 * (rand() % 3), 0, 1};
}
static void defenseInit(void) {
  s.y = s.target = 15;
  wave();
}
static void aim(enum Action a, double x, double y) {
  if (a == Tap || a == Drag)
    s.target = clamp((y - 6) * 30 / 18, 5, 25);
  if (a == Up || a == Down)
    s.target = clamp(s.target + (a == Up ? 10 : -10), 5, 25);
  if (a == Left || a == Right)
    s.target = a == Left ? 5 : 25;
  if (a == Tap || a == Fire)
    s.cool = 0;
}
static double invasion(void) { return 48 + fmin(120, s.level * 9); }
static void defend(double d) {
  s.y += clamp(s.target - s.y, -90 * d, 90 * d);
  s.cool -= d;
  if (s.cool <= 0) {
    for (int i = 8; i < 24; i++)
      if (!s.a[i].kind) {
        s.a[i] = (Object){23, s.y, 0, 1};
        break;
      }
    s.cool = .31;
  }
  for (int i = 8; i < 24; i++)
    if (s.a[i].kind && (s.a[i].x += 400 * d) > 500)
      s.a[i].kind = 0;
  int count = 0;
  for (int j = 0; j < s.n; j++) {
    Object *e = s.a + j;
    if (!e->kind)
      continue;
    e->x -= invasion() * d;
    if (e->x <= 20) {
      s.mode = Lost;
      return;
    }
    for (int i = 8; i < 24; i++) {
      Object *b = s.a + i;
      if (b->kind && fabs(b->x - e->x) < 7 && fabs(b->y - e->y) < 4) {
        b->kind = e->kind = 0;
        s.score++;
        break;
      }
    }
    count += e->kind;
  }
  if (!count) {
    s.level++;
    wave();
  }
}
static void fleet(double w) {
  box(20, s.target, 480, 1, 0x382052);
  sprite(0x80e0f8fef8e080, 12, s.y - 3, 1, 0x67faff);
  for (int i = 8; i < 24; i++)
    if (s.a[i].kind)
      box(s.a[i].x, s.a[i].y, 5, 1, 0xffdd66);
  for (int i = 0; i < s.n; i++)
    if (s.a[i].kind)
      sprite(active->icon, s.a[i].x - 4, s.a[i].y - 3, 1, active->color);
}
static const Title defense = {
    "Cosmic Defense",
    "defense",
    "Drag vertically / ↑ ↓  aim auto-fire     Tap / Space  extra shot",
    0xef84ff,
    0x42663cdbff5a24,
    defenseInit,
    defend,
    aim,
    fleet};
