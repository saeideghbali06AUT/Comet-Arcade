#include <assert.h>
#include <stdio.h>
#include <string.h>
static int records[256];
static int readScore(const char *key) { return records[(unsigned char)*key]; }
static void writeScore(const char *key, int v) {
  records[(unsigned char)*key] = v;
}
#include "Engine.h"
#define box(...) ((void)0)
#define sprite(...) ((void)0)
#include "Catalog.h"
#include "Launcher.h"
#include "Input.h"
int main(void) {
  launch(&rally);
  s.x = 13;
  s.dx = -260;
  advance(.008);
  assert(s.score == 1 && s.dx > 260);
  s.x = 12;
  s.dx = -300;
  s.y = 2;
  s.target = 25;
  advance(.008);
  assert(s.mode == Lost);
  launch(&hopper);
  s.a[0] = (Object){38.1, 15};
  advance(.008);
  assert(s.score == 1 && gap() < 9);
  s.a[1] = (Object){48, 5};
  advance(.008);
  assert(s.mode == Lost);
  launch(&serpent);
  s.x = 9;
  s.y = 2;
  advance(.24);
  assert(s.n == 5 && interval() < .23);
  input(Up, 0, 0);
  advance(.7);
  assert(s.mode == Lost);
  launch(&defense);
  s.n = 1;
  s.a[0] = (Object){27, 15, 0, 1};
  advance(.008);
  assert(s.score == 1 && invasion() > 48);
  s.a[0].x = 20;
  advance(.008);
  assert(s.mode == Lost);
  launch(&blast);
  s.x = s.a[0].x - 15;
  s.y = s.a[0].y;
  advance(.008);
  assert(s.score == 1 && s.dx < 0);
  s.x = 12;
  s.y = s.target;
  advance(.008);
  assert(s.dx > 280);
  s.dx = -300;
  s.x = 12;
  s.y = 2;
  advance(.008);
  assert(s.mode == Lost);
  launch(&rush);
  input(Tap, s.x, 0);
  assert(s.score == 1 && lifetime() < 2.2);
  double old = s.x;
  advance(.01);
  assert(old != s.x);
  advance(8);
  assert(s.mode == Lost);
  launch(&mayhem);
  old = s.x;
  input(Tap, s.x, 0);
  advance(.05);
  assert(s.x != old && s.y > 0 && s.score == 1 && lifetime() < 2.2);
  advance(8);
  assert(s.mode == Lost);
  launch(&dash);
  s.a[0].x = 42;
  s.y = 10;
  advance(.01);
  assert(s.score == 1 && tempo() > 148);
  s.a[1].x = 50;
  s.y = 0;
  advance(.008);
  assert(s.mode == Lost);
  launch(&quest);
  advance(.12);
  input(Fire, 0, 0);
  advance(.6);
  assert(s.score == 1 && strideSpeed() > 91);
  advance(2);
  assert(s.mode == Lost);
  for (int width = 360; width <= 1085; width += 25) {
    cleanup();
    selection = 0;
    barInput(width - 10, 15, width, false);
    assert(selection == 1);
    barInput(10, 15, width, false);
    assert(selection == 0);
    barInput(34 + (slots(width) / 2 + .5) * (width - 68) / slots(width), 15,
             width, false);
    assert(active == &run);
    barInput(5, 15, width, false);
    assert(s.run.slide > 0);
    barInput(width - 50, 15, width, false);
    assert(s.mode == Paused);
    barInput(width - 50, 15, width, false);
    assert(s.mode == Playing);
    barInput(width - 10, 15, width, false);
    assert(!s.run.slide);
    barInput(width - 90, 15, width, false);
    assert(!active);
  }
  for (int i = 0; i < Count; i++) {
    for (int k = 0; k < i; k++)
      assert(strcmp(titles[i]->key, titles[k]->key));
    launch(titles[i]);
    advance(.02);
    pauseGame();
    Session saved;
    memcpy(&saved, &s, sizeof s);
    input(Tap, 1, 1);
    advance(2);
    assert(!memcmp(&saved, &s, sizeof s));
    resumeGame();
    advance(.01);
    assert(s.time > saved.time);
    s.score = s.run.score = 71 + i;
    advance(.001);
    cleanup();
    for (int k = 0; k < i; k++)
      assert(strcmp(titles[i]->key, titles[k]->key));
    launch(titles[i]);
    assert(best == 71 + i);
    s.mode = Lost;
    restart();
    assert(s.mode == Playing && !s.score && !s.time);
    for (int j = 0; j < 20000; j++) {
      if (s.mode == Lost)
        restart();
      if (!(j % 19))
        input(rand() % 7, rand() % 500, rand() % 30);
      advance(.016);
      active->render(500);
    }
    puts(active->name);
  }
}
