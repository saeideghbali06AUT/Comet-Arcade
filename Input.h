static void toggle(void) {
  if (s.mode == Playing)
    pauseGame();
  else if (s.mode == Paused)
    resumeGame();
  else if (active)
    restart();
}
static void barInput(double x, double y, double w, bool drag) {
  if (!active) {
    if (!drag)
      menuTap(x, w);
    return;
  }
  if (x >= w - 102) {
    if (drag)
      return;
    if (x < w - 68)
      cleanup();
    else if (x < w - 34)
      toggle();
    else
      restart();
    return;
  }
  if (s.mode != Playing) {
    if (!drag)
      toggle();
    return;
  }
  double field = w - 102 - (active == &run ? 0 : 46);
  if (x < field)
    input(drag ? Drag : Tap, clamp(500 * x / field, 0, 499.99),
          clamp(y, 0, 30));
}
#ifdef __OBJC__
static void animations(void) {
  motion = !motion;
  [NSUserDefaults.standardUserDefaults setBool:!motion forKey:@"still"];
}
static void mouse(NSPoint p, bool drag) {
  if (NSPointInRect(p, rect(40, 159, 880, 51))) {
    barInput((p.x - 40) * barWidth() / 880, (p.y - 159) * 30 / 51, barWidth(),
             drag);
    return;
  }
  if (drag)
    return;
  if (NSPointInRect(p, rect(30, 22, 232, 40)))
    animations();
  for (int i = 0; i < Count; i++)
    if (NSPointInRect(p, tile(i))) {
      selection = i;
      launch(titles[i]);
    }
}
static void keyboard(NSEvent *e) {
  int k = e.keyCode;
  if (e.isARepeat && (active == &run || k < 123 || k > 126))
    return;
  if (k == 46) {
    cleanup();
    return;
  }
  if (k == 0) {
    animations();
    return;
  }
  if (k == 35 || k == 53) {
    toggle();
    return;
  }
  if (!active) {
    if (k == 123 || k == 124 || k == 125 || k == 126)
      navigate(k == 123 ? -1 : k == 124 ? 1 : k == 125 ? 5 : -5);
    if (k == 36 || k == 49)
      launch(titles[selection]);
  } else if (k == 15)
    restart();
  else if (k == 36 || k == 49 || k == 126) {
    if (s.mode != Playing)
      toggle();
    else
      input(k == 126 ? Up : Fire, 0, 0);
  } else if (k >= 123 && k <= 125)
    input(k == 123 ? Left : k == 124 ? Right : Down, 0, 0);
}
#endif
