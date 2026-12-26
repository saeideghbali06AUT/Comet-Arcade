static void wall(void) {
  s.n = 0;
  for (int i = 0; i < 20; i++)
    if ((i + s.level) % 7) {
      s.a[s.n++] = (Object){360 + i / 5 * 30, 3 + i % 5 * 6, 0, 1};
    }
}
static void blastInit(void) {
  s.x = 70;
  s.y = s.target = 15;
  s.dx = 280;
  s.dy = 47;
  wall();
}
static void bounce(double d) {
  s.x += s.dx * d;
  s.y += s.dy * d;
  if (s.y < 2 || s.y > 28) {
    s.y = clamp(s.y, 2, 28);
    s.dy = -s.dy;
  }
  if (s.x >= 498)
    s.dx = -fabs(s.dx);
  if (s.x <= 12 && s.dx < 0) {
    if (fabs(s.target - s.y) > 7) {
      s.mode = Lost;
      return;
    }
    s.dx = 280 + fmin(220, 10 * s.score);
    s.dy = 15 * (s.y - s.target) + 9;
  }
  int left = 0;
  for (int i = 0; i < s.n; i++) {
    Object *b = s.a + i;
    if (!b->kind)
      continue;
    if (fabs(s.x - b->x) < 15 && fabs(s.y - b->y) < 4.5) {
      b->kind = 0;
      s.dx = -s.dx;
      s.score++;
      return;
    }
    left++;
  }
  if (!left) {
    s.level++;
    wall();
    s.x = 80;
    s.dx = fabs(s.dx);
  }
}
static void blocks(double w) {
  box(7, s.target - 5, 4, 10, active->color);
  box(s.x - 2, s.y - 2, 4, 4, 0xffffff);
  int colors[] = {0xf25075, 0xff9041, 0xffde66, 0x60ebda};
  for (int i = 0; i < s.n; i++)
    if (s.a[i].kind) {
      Object b = s.a[i];
      box(b.x - 13, b.y - 2, 26, 5, colors[(int)(b.x / 30) % 4]);
      box(b.x - 13, b.y + 2, 26, 1, 0xffebbf);
    }
}
static const Title blast = {
    "Brick Blast",
    "wall",
    "Drag vertically / ↑ ↓   Offset your return to change angle",
    0xff9856,
    0xee77ee77001818,
    blastInit,
    bounce,
    paddleInput,
    blocks};
