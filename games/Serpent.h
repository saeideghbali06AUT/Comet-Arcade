static bool occupied(int x, int y, int n) {
  for (int i = 0; i < n; i++)
    if (s.a[i].x == x && s.a[i].y == y)
      return true;
  return false;
}
static void fruit(void) {
  do {
    s.x = rand() % 64;
    s.y = rand() % 5;
  } while (occupied(s.x, s.y, s.n));
}
static void snakeInit(void) {
  s.n = 4;
  s.dir = s.next = 3;
  for (int i = 0; i < s.n; i++)
    s.a[i] = (Object){8 - i, 2};
  fruit();
}
static void steer(enum Action a, double x, double y) {
  int k = a == Tap     ? (int)clamp(x / 125, 0, 3)
          : a == Left  ? 0
          : a == Down  ? 1
          : a == Up    ? 2
          : a == Right ? 3
                       : -1;
  if (k >= 0 && k + s.dir != 3)
    s.next = k;
}
static double interval(void) { return fmax(.09, .23 - .009 * s.score); }
static void crawl(double d) {
  s.clock += d;
  if (s.clock < interval())
    return;
  s.clock -= interval();
  s.dir = s.next;
  int x = s.a[0].x + (s.dir == 3) - (s.dir == 0),
      y = s.a[0].y + (s.dir == 2) - (s.dir == 1);
  bool eat = x == s.x && y == s.y;
  if (x < 0 || x >= 64 || y < 0 || y >= 5 || occupied(x, y, s.n - !eat)) {
    s.mode = Lost;
    return;
  }
  if (eat) {
    s.score++;
    if (s.n < 160)
      s.n++;
  }
  for (int i = s.n - 1; i; i--)
    s.a[i] = s.a[i - 1];
  s.a[0] = (Object){x, y};
  if (eat)
    fruit();
}
static void snakeDraw(double w) {
  for (int i = 0; i < s.n; i++)
    box(26 + s.a[i].x * 7, 1 + s.a[i].y * 6, 6, 5,
        i ? active->color : 0xffffff);
  box(26 + s.x * 7, 1 + s.y * 6, 6, 5, 0xff5268);
}
static const Title serpent = {
    "Pixel Serpent",
    "serpent",
    "Tap quarters   ←   ↓   ↑   →    or use arrows     Eat red fruit",
    0xb5f754,
    0x7e40407e02027e,
    snakeInit,
    crawl,
    steer,
    snakeDraw};
