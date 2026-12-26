#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

export SDL_VIDEODRIVER=dummy
export SDL_AUDIODRIVER=dummy

./tests/bin/LowLevel
./tests/bin/EventsTest
./tests/bin/ImageTest
./tests/bin/TTFTest
./tests/bin/AudioTest
./tests/bin/GLTest
echo "All tests passed"
