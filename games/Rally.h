static void serve(void) {
  s.x = 250;
  s.y = 15;
  s.dx = 260 + fmin(240, s.score * 16);
  s.dy = 30 + rand() % 36;
}
static void rallyInit(void) {
  s.target = s.v = 15;
  serve();
}
static void rallyStep(double d) {
  s.x += s.dx * d;
  s.y += s.dy * d;
  if (s.y < 2 || s.y > 28) {
    s.dy = -s.dy;
    s.y = clamp(s.y, 2, 28);
  }
  double speed = 24 + fmin(32, s.score * 2);
  s.v += clamp(s.y - s.v, -speed * d, speed * d);
  if (s.x < 12 && s.dx < 0) {
    if (fabs(s.y - s.target) > 7) {
      s.mode = Lost;
      return;
    }
    s.dx = 260 + fmin(240, 16 * ++s.score);
    s.dy = (s.y - s.target) * 14 + 6;
  }
  if (s.x > 488 && s.dx > 0) {
    if (fabs(s.y - s.v) > 6) {
      s.score += 3;
      serve();
      return;
    }
    s.dx = -s.dx;
    s.dy = (rand() % 2 ? 1 : -1) * (38 + rand() % 42);
  }
}
static void rallyDraw(double w) {
  for (int i = 1; i < 30; i += 5)
    box(249, i, 2, 2, 0x744693);
  box(7, s.target - 5, 4, 10, active->color);
  box(489, s.v - 5, 4, 10, 0xff5389);
  box(s.x - 2, s.y - 2, 4, 4, 0xffffff);
}
static const Title rally = {
    "Neon Rally",
    "rally",
    "Drag vertically / ↑ ↓   Return +1   Beat the pink paddle +3",
    0x70eeff,
    0x818199998181,
    rallyInit,
    rallyStep,
    paddleInput,
    rallyDraw};
