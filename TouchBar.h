- (NSTouchBarItem *)touchBar:(NSTouchBar *)bar
       makeItemForIdentifier:(NSString *)key {
  NSCustomTouchBarItem *item =
      [[NSCustomTouchBarItem alloc] initWithIdentifier:key];
  strip = [[Runner alloc] initWithFrame:rect(0, 0, 1085, 30)];
  strip.allowedTouchTypes = NSTouchTypeMaskDirect;
  [strip setContentHuggingPriority:1
                    forOrientation:NSLayoutConstraintOrientationHorizontal];
  [strip setContentCompressionResistancePriority:250
                                  forOrientation:
                                      NSLayoutConstraintOrientationHorizontal];
  item.view = strip;
  return item;
}
