#import <Foundation/Foundation.h>
#include <assert.h>
#include <string.h>
#include "Scores.h"
#include "Engine.h"
#define box(...) ((void)0)
#define sprite(...) ((void)0)
#define HEADLESS
#include "Catalog.h"
int main(int argc, char **argv) {
  @autoreleasepool {
    assert(argc == 2);
    for (int i = 0; i < Count; i++) {
      const char *key = titles[i]->key;
      if (!strcmp(argv[1], "write"))
        writeScore(key, 120 + i);
      else {
        assert(readScore(key) == 120 + i);
        [NSUserDefaults.standardUserDefaults removeObjectForKey:@(key)];
      }
    }
    assert([NSUserDefaults.standardUserDefaults synchronize]);
  }
}
