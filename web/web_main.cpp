// Browser counterpart of src/sdl_main.cpp. The page drives the firmware: it
// calls web_tick() once per animation frame and paints the returned pixels.
#include <M5Unified.h>
#include <emscripten/emscripten.h>

void setup();
void loop();

namespace {
constexpr int kWidth = 240;
constexpr int kHeight = 135;
constexpr int kG0Pin = 39; // M5Unified's desktop build reads BtnA from here.

uint8_t rgb[kWidth * kHeight * 3];
uint8_t rgba[kWidth * kHeight * 4]; // The layout canvas ImageData expects.
} // namespace

extern "C" {

// The Makefile links lgfx::delay() to this. A real delay would freeze the tab,
// and requestAnimationFrame already paces loop().
void __wrap__ZN4lgfx2v15delayEm(unsigned long) {}

EMSCRIPTEN_KEEPALIVE void web_setup() {
  lgfx::Panel_sdl::setup(); // Releases every emulated GPIO pin.
  setup();
}

EMSCRIPTEN_KEEPALIVE void web_set_g0(bool pressed) {
  if (pressed) {
    lgfx::gpio_lo(kG0Pin);
  } else {
    lgfx::gpio_hi(kG0Pin);
  }
}

EMSCRIPTEN_KEEPALIVE const uint8_t *web_tick() {
  loop();
  M5.Display.readRectRGB(0, 0, kWidth, kHeight, rgb);
  for (int i = 0; i < kWidth * kHeight; i++) {
    rgba[i * 4] = rgb[i * 3];
    rgba[i * 4 + 1] = rgb[i * 3 + 1];
    rgba[i * 4 + 2] = rgb[i * 3 + 2];
    rgba[i * 4 + 3] = 255;
  }
  return rgba;
}
}
