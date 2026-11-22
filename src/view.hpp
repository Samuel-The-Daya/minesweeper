#pragma once
#include "raylib.h"
#include <cassert> // assert()

namespace Minesweeper {

	class MinesweeperView {

        // Texture References
        Texture2D bomb;
        Texture2D hidden;
        Texture2D revealed;

        Texture2D flag;
        Texture2D confused;

    public:

        // Constructor & Destructor References
        MinesweeperView();
        ~MinesweeperView();

        /** @brief Render the current model using already loaded resources. */
        void draw(const MinesweeperModel& model);

        /** @brief Window width in pixels, available before view construction. */
        static int windowW();
        /** @brief Window height in pixels, available before view construction. */
        static int windowH();
    };

}