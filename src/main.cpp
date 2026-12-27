// M5Unified works on the device and in the emulator. The keyboard needs
// <M5Cardputer.h>, which only compiles for the device.
#include <M5Unified.h>

bool on;
const char *text[] = {"Press the G0 button", "up-right to turn the",
                      "flashlight on"};
const int lines = 3;

void displayText() {
  M5.Display.fillScreen(TFT_BLACK);
  int x = 0; // 20 char * 12px each is 240px, so the entire width.
  int y = (M5.Display.height() - (M5.Display.fontHeight() * lines)) / 2;
  for (int i = 0; i < lines; i++) {
    M5.Display.drawString(text[i], x, y + (i * M5.Display.fontHeight()));
  }
}

void flashlightOn() { M5.Display.fillScreen(TFT_WHITE); }

void setup() {
  M5.begin();

  // The emulator starts in landscape; the device may start in portrait.
  if (M5.Display.width() < M5.Display.height()) {
    M5.Display.setRotation(1);
  }

  M5.Display.setTextSize(2);
  on = true;
  M5.Display.setBrightness(255);
  flashlightOn();
}

void loop() {
  M5.delay(8);
  M5.update();
  if (M5.BtnA.wasPressed()) {
    if (on) {
      displayText();
    } else {
      flashlightOn();
    }
    on = !on;
  }
}
