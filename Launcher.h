static int selection;
static double menuPhase;
static bool motion = true;
static int slots(double w) {
  return fmin(Count, fmax(1, floor((w - 68) / 140)));
}
static int firstSlot(int n) { return (selection - n / 2 + Count) % Count; }
static void navigate(int delta) {
  selection = (selection + delta + Count) % Count;
}
static void menuTap(double x, double w) {
  if (x < 34)
    navigate(-1);
  else if (x >= w - 34)
    navigate(1);
  else {
    int n = slots(w);
    selection = (firstSlot(n) + (int)((x - 34) * n / (w - 68))) % Count;
    launch(titles[selection]);
  }
}
#ifdef __OBJC__
static void launcher(double w) {
  int n = slots(w);
  double width = (w - 68) / n;
  box(0, 0, w, 30, 0x090b18);
  label(@"◀", 17, 15, 14, 0xffffff);
  label(@"▶", w - 17, 15, 14, 0xffffff);
  for (int i = 0; i < n; i++) {
    int k = (firstSlot(n) + i) % Count;
    const Title *t = titles[k];
    double x = 34 + i * width;
    pill(x + 2, 1, width - 4, 28, 5, k == selection ? 0x34334f : 0x17192f);
    sprite(t->icon, x + 10,
           7 + (motion ? 2 * sin(menuPhase) * (i % 2 ? 1 : -1) : 0), 2,
           t->color);
    label(@(t->name), x + width / 2 + 10, 15, 11, t->color);
  }
}
#endif
