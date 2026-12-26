static Object island(int i, double x) {
  int heights[] = {4, 8, 5, 9, 6, 4, 7, 9};
  return (Object){x, heights[i % 8], i % 3 == 2, 0};
}
static void questInit(void) {
  s.y = 4;
  s.dir = 1;
  for (int i = 0; i < 7; i++)
    s.a[i] = island(i, i * 100);
  s.n = 7;
  s.a[0].kind = 1;
}
static void vault(enum Action a, double x, double y) {
  if ((a == Tap || a == Up || a == Fire) && s.dir) {
    s.v = 79;
    s.dir = 0;
  }
}
static double strideSpeed(void) { return 91 + fmin(37, s.score * 1.5); }
static void travel(double d) {
  double old = s.y;
  s.v -= 260 * d;
  s.y += s.v * d;
  s.dir = 0;
  for (int i = 0; i < 7; i++) {
    Object *p = s.a + i;
    p->x -= strideSpeed() * d;
    if (p->x < -80)
      *p = island(s.n++, p->x + 700);
    double offset = 50 - p->x;
    if (offset < 0 || offset > 77)
      continue;
    if (old >= p->y && s.y <= p->y) {
      s.y = p->y;
      s.v = 0;
      s.dir = 1;
      if (!p->kind) {
        p->kind = 1;
        s.score++;
      }
    }
    if (p->v && fabs(offset - 63) < 6 && s.y < p->y + 5)
      s.mode = Lost;
  }
  if (s.y < 0)
    s.mode = Lost;
}
static void ruins(double w) {
  for (int i = 0; i < 7; i++) {
    Object p = s.a[i];
    box(p.x, 0, 77, p.y, 0x605082);
    box(p.x, p.y - 2, 77, 2, active->color);
    for (int j = 0; j < 5; j++)
      box(p.x + j * 15, 0, 2, p.y - 2, 0x33274a);
    if (p.v)
      sprite(0x24427e5aff, p.x + 59, p.y, 1, 0xff5444);
    if (!p.kind)
      box(p.x + 22, p.y + 4, 3, 5, 0xffda57);
  }
  sprite(active->icon, 46, s.y, 1, 0xfff5c7);
  box(43, s.y + 3, 7, 2, 0xf66146);
}
static const Title quest = {
    "Pixel Quest",
    "quest",
    "Tap / Space  jump before gaps and red crabs    Land on new islands",
    0x68ebb0,
    0x7e425a7e183c24,
    questInit,
    travel,
    vault,
    ruins};
