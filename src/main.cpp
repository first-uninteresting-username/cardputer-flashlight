// M5Unified works on the device and in the emulator. The keyboard needs
// <M5Cardputer.h>, which only compiles for the device.
#include <M5Unified.h>

void setup() {
  M5.begin();

  // The emulator starts in landscape; the device may start in portrait.
  if (M5.Display.width() < M5.Display.height()) {
    M5.Display.setRotation(1);
  }
  M5.Display.setTextSize(2);
  M5.Display.println("Hello, Cardputer!");
  M5_LOGI("Screen: %dx%d", (int)M5.Display.width(), (int)M5.Display.height());
}

void loop() {
  M5.delay(8);
  M5.update();
}
