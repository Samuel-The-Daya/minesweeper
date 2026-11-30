#!/bin/bash
set -euo pipefail

# Get EMSDK on the PATH
cd C:\emsdk
source emsdk_env.sh

# Get into the /src folder
cd C:/Users/jdaya/Documents/GitHub/minesweeper
cd src

# Build to Web Assembly
em++ -o C:/Users/jdaya/Documents/GitHub/minesweeper/build/external/raylib-master/src/minshell.html \
    main.cpp manager.cpp minesweeper/inputRecord.cpp minesweeper/minesweeper_cell.cpp minesweeper/minesweeper_controller.cpp minesweeper/minesweeper_layout.cpp minesweeper/minesweeper_model.cpp minesweeper/minesweeper_view.cpp -Os -Wall C:/Users/jdaya/Documents/GitHub/minesweeper/build/external/raylib-master/src/libraylib.a \
    -I. -I C:/Users/jdaya/Documents/GitHub/minesweeper/build/external/raylib-master/src \
    -L. -L C:/Users/jdaya/Documents/GitHub/minesweeper/src \
    -s USE_GLFW=3 \
    -s ASYNCIFY \
    --shell-file C:/Users/jdaya/Documents/GitHub/minesweeper/build/external/raylib-master/src/shell.html \
    --preload-file C:/Users/jdaya/Documents/GitHub/minesweeper/resources \
    -s TOTAL_STACK=64MB \
    -s INITIAL_MEMORY=128MB \
    -s ASSERTIONS \
    -DPLATFORM_WEB

# Get into /out
cd C:/Users/jdaya/Documents/GitHub/minesweeper/build/external/raylib-master/src/

# Run the game
emrun minshell.html