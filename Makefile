OBNC ?= obnc
CC ?= cc
AR ?= ar
PKG_CONFIG ?= pkg-config

OBNC_PATH := $(shell command -v $(OBNC))
OBNC_PREFIX := $(shell dirname "$$(dirname "$(OBNC_PATH)")")
OBNC_COMPILE ?= $(if $(OBNC_PATH),$(dir $(OBNC_PATH))obnc-compile,obnc-compile)
OBNC_LIBDIR := $(OBNC_PREFIX)/lib/obnc
OBNC_INCLUDEDIR := $(OBNC_PREFIX)/include

SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3 sdl3-image sdl3-ttf)
SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl3 sdl3-image sdl3-ttf)
CFLAGS ?= -O2 -Wall -Wextra
CPPFLAGS += -I$(OBNC_INCLUDEDIR) $(SDL_CFLAGS)

ARCHIVE := libsdl3.a
MODULES := SDL3 SDL3Image SDL3TTF SDL3Audio SDL SDLImage SDLTTF SDLAudio
OBNC_OBJECTS := .obnc/SDL.obn.o .obnc/SDLImage.obn.o .obnc/SDLTTF.obn.o .obnc/SDLAudio.obn.o
C_OBJECTS := .obnc/SDL3-impl.o .obnc/SDL3Image-impl.o .obnc/SDL3TTF-impl.o .obnc/SDL3Audio-impl.o

TEST_MODULES := LowLevel EventsTest ImageTest TTFTest AudioTest GLTest
TEST_TARGETS := $(addprefix tests/bin/,$(TEST_MODULES))
GL_TEST_TARGETS := tests/bin/GLTest tests/bin/GLContextTest
EXAMPLE_MODULES := SDLDemo GLDemo BindingsDemo
EXAMPLE_TARGETS := $(addprefix examples/,$(EXAMPLE_MODULES))

OBNC_RUNTIME := $(OBNC_LIBDIR)/OBNC.o
OBNC_STDLIB := $(OBNC_LIBDIR)/Out.o

.PHONY: all test test-gl examples clean .obnc-dir

.obnc-dir:
	mkdir -p .obnc
	mkdir -p tests/bin
	mkdir -p examples

all: $(ARCHIVE)

$(ARCHIVE): $(C_OBJECTS) $(OBNC_OBJECTS)
	$(AR) rcs $@ $^

.obnc/SDL3.h .obnc/SDL3.c &: SDL3.obn | .obnc-dir
	$(OBNC_COMPILE) SDL3.obn

.obnc/SDL3Image.h .obnc/SDL3Image.c &: SDL3Image.obn .obnc/SDL3.h | .obnc-dir
	$(OBNC_COMPILE) SDL3Image.obn

.obnc/SDL3TTF.h .obnc/SDL3TTF.c &: SDL3TTF.obn .obnc/SDL3.h | .obnc-dir
	$(OBNC_COMPILE) SDL3TTF.obn

.obnc/SDL3Audio.h .obnc/SDL3Audio.c &: SDL3Audio.obn .obnc/SDL3.h | .obnc-dir
	$(OBNC_COMPILE) SDL3Audio.obn

.obnc/SDL.h .obnc/SDL.c &: SDL.obn .obnc/SDL3.h | .obnc-dir
	$(OBNC_COMPILE) SDL.obn

.obnc/SDLImage.h .obnc/SDLImage.c &: SDLImage.obn .obnc/SDL.h | .obnc-dir
	$(OBNC_COMPILE) SDLImage.obn

.obnc/SDLTTF.h .obnc/SDLTTF.c &: SDLTTF.obn .obnc/SDL.h | .obnc-dir
	$(OBNC_COMPILE) SDLTTF.obn

.obnc/SDLAudio.h .obnc/SDLAudio.c &: SDLAudio.obn .obnc/SDL.h .obnc/SDL3Audio.h | .obnc-dir
	$(OBNC_COMPILE) SDLAudio.obn

.obnc/SDL3-impl.o: SDL3.c SDL3Interop.h .obnc/SDL3.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/SDL3Image-impl.o: SDL3Image.c SDL3Interop.h .obnc/SDL3.h .obnc/SDL3Image.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/SDL3TTF-impl.o: SDL3TTF.c SDL3Interop.h .obnc/SDL3.h .obnc/SDL3TTF.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/SDL3Audio-impl.o: SDL3Audio.c SDL3Interop.h .obnc/SDL3.h .obnc/SDL3Audio.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/SDL.obn.o: .obnc/SDL.c .obnc/SDL3.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/SDLImage.obn.o: .obnc/SDLImage.c .obnc/SDL.h .obnc/SDL3Image.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/SDLTTF.obn.o: .obnc/SDLTTF.c .obnc/SDL.h .obnc/SDL3TTF.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/SDLAudio.obn.o: .obnc/SDLAudio.c .obnc/SDL.h .obnc/SDL3Audio.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/%.c: tests/%.obn | .obnc-dir
	$(OBNC_COMPILE) -e $<

.obnc/%.c: examples/%.obn | .obnc-dir
	$(OBNC_COMPILE) -e $<

.obnc/%.o: .obnc/%.c | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

tests/bin/AudioTest: EXTRA_LIBS := $(OBNC_LIBDIR)/Files.o
examples/BindingsDemo: EXTRA_LIBS := $(OBNC_LIBDIR)/Files.o $(OBNC_LIBDIR)/Math.o

tests/bin/%: .obnc/%.o $(ARCHIVE) | .obnc-dir
	mkdir -p tests/bin
	$(CC) -o $@ $< $(ARCHIVE) $(OBNC_RUNTIME) $(OBNC_STDLIB) $(EXTRA_LIBS) $(SDL_LIBS) -lgc -lm

examples/%: .obnc/%.o $(ARCHIVE) | .obnc-dir
	mkdir -p examples
	$(CC) -o $@ $< $(ARCHIVE) $(OBNC_RUNTIME) $(OBNC_STDLIB) $(EXTRA_LIBS) $(SDL_LIBS) -lgc -lm

test: $(TEST_TARGETS)
	SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./tests/run_tests.sh

test-gl: $(GL_TEST_TARGETS)
	SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy ./tests/bin/GLTest
	SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy ./tests/bin/GLContextTest

examples: $(EXAMPLE_TARGETS)

clean:
	rm -rf $(ARCHIVE) .obnc tests/bin $(EXAMPLE_TARGETS)
