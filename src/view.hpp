#pragma once
#include "raylib.h"
#include "minesweeper_model.hpp"
#include <cassert> // assert()

namespace Minesweeper {

	class MinesweeperView {
    private:

        // Texture References
        Texture2D bomb;
        Texture2D hidden;
        Texture2D revealed;
        Texture2D detonated;

        Texture2D flag;
        Texture2D confused;

        Texture2D one;
        Texture2D two;
        Texture2D three;
        Texture2D four;
        Texture2D five;
        Texture2D six;
        Texture2D seven;
        Texture2D eight;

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