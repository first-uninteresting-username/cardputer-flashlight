# Builds the real firmware as WebAssembly. Run it through `web-build`, which
# first downloads the libraries into .pio/libdeps/emulator.
ROOT := ..
LIBS := $(ROOT)/.pio/libdeps/emulator
OBJ := $(ROOT)/.pio/build/web
DIST := dist

SRCS := $(ROOT)/src/main.cpp web_main.cpp \
  $(LIBS)/M5Unified/src/M5Unified.cpp \
  $(shell find $(LIBS)/M5GFX/src -name '*.cpp' -o -name '*.c')
OBJS := $(patsubst %,$(OBJ)/%.o,$(subst $(ROOT)/,,$(SRCS)))

CFLAGS := -O2 -sUSE_SDL=2 -DM5GFX_BOARD=board_M5Cardputer -MMD -MP \
  -I$(LIBS)/M5GFX/src -I$(LIBS)/M5Unified/src
LDFLAGS := -O2 -sUSE_SDL=2 -sMODULARIZE -sEXPORT_ES6 -sENVIRONMENT=web \
  -sALLOW_MEMORY_GROWTH -sEXPORTED_RUNTIME_METHODS=HEAPU8 --no-entry \
  -Wl,--wrap=_ZN4lgfx2v15delayEm

.PHONY: all clean
all: $(DIST)/flashlight.js $(DIST)/index.html $(DIST)/before-after.jpg

$(DIST)/flashlight.js: $(OBJS) Makefile
	@mkdir -p $(DIST)
	em++ $(OBJS) $(LDFLAGS) -o $@

$(DIST)/index.html: index.html
	@mkdir -p $(DIST)
	cp $< $@

$(DIST)/before-after.jpg: $(ROOT)/docs/before-after.jpg
	@mkdir -p $(DIST)
	cp $< $@

# PlatformIO compiles everything as C++ for the emulator (-xc++); do the same.
$(OBJ)/web_main.cpp.o: web_main.cpp Makefile
	@mkdir -p $(@D)
	em++ -xc++ -std=c++17 $(CFLAGS) -c $< -o $@

$(OBJ)/%.o: $(ROOT)/% Makefile
	@mkdir -p $(@D)
	em++ -xc++ -std=c++17 $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ) $(DIST)

-include $(OBJS:.o=.d)
