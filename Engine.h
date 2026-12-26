#include "game.h"
#include <math.h>
#include <stdbool.h>
enum Mode { Library, Playing, Paused, Lost };
enum Action { Tap, Drag, Left, Right, Down, Up, Fire };
typedef struct {
  double x, y, v;
  int kind;
} Object;
// One value-owned session. Reset and cleanup never allocate.
typedef struct {
  enum Mode mode;
  Game run;
  int score, n, dir, next, lives, level;
  double time, x, y, v, dx, dy, target, cool, clock;
  Object a[160];
} Session;
static Session s;
static double clamp(double x, double lo, double hi) {
  return fmax(lo, fmin(hi, x));
}
typedef struct {
  const char *name, *key, *help;
  int color;
  unsigned long long icon;
  void (*initialize)(void);
  void (*update)(double);
  void (*input)(enum Action, double, double);
  void (*render)(double);
} Title;
static const Title *active;
static int best;
static void cleanup(void) {
  s = (Session){0};
  active = NULL;
}
static void restart(void) {
  s = (Session){.mode = Playing, .lives = 3};
  active->initialize();
}
static void launch(const Title *title) {
  cleanup();
  active = title;
  best = readScore(title->key);
  restart();
}
static void pauseGame(void) {
  if (s.mode == Playing)
    s.mode = Paused;
}
static void resumeGame(void) {
  if (s.mode == Paused)
    s.mode = Playing;
}
static void input(enum Action a, double x, double y) {
  if (s.mode == Playing)
    active->input(a, x, y);
}
static void advance(double elapsed) {
  while (elapsed > 0 && s.mode == Playing) {
    double dt = fmin(.008, elapsed);
    s.time += dt;
    active->update(dt);
    elapsed -= dt;
    if (s.score > best) {
      best = s.score;
      writeScore(active->key, best);
    }
  }
}
static void paddleInput(enum Action a, double x, double y) {
  if (a == Up || a == Down)
    s.target += a == Up ? 4 : -4;
  if (a == Tap || a == Drag)
    s.target = clamp((y - 6) * 30 / 18, 5, 25);
  s.target = clamp(s.target, 5, 25);
}
