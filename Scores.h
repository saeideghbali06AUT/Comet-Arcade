static int readScore(const char *key) {
  return (int)[NSUserDefaults.standardUserDefaults integerForKey:@(key)];
}
static void writeScore(const char *key, int score) {
  [NSUserDefaults.standardUserDefaults setInteger:score forKey:@(key)];
}
