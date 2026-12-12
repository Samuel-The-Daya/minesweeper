#pragma once
#include "raylib.h"
#include "minesweeper_model.hpp"
#include "view.hpp"
#include <cassert> // assert()

namespace Minesweeper {

    /// <summary>
    /// View class for minesweeper
    /// </summary>
    class MinesweeperView {
    private:
        
        // List of all textures

        // Cell textures
        Texture2D bomb;
        Texture2D hidden;
        Texture2D revealed;
        Texture2D detonated;

        // Cell state textures
        Texture2D flag;
        Texture2D wrongFlag;
        Texture2D confused;

        // Mine count number textures
        Texture2D one;
        Texture2D two;
        Texture2D three;
        Texture2D four;
        Texture2D five;
        Texture2D six;
        Texture2D seven;
        Texture2D eight;

        // Smiley face textures
        Texture2D happy;
        Texture2D solved;
        Texture2D worried;
        Texture2D sad;

        // Miscellanous board & UI textures
        Texture2D boardCover;
        Texture2D pause;
        Texture2D play;
        Texture2D undo;
        Texture2D replay;
        Texture2D stop;
        Texture2D leave;

        // Custom font
        Font font;

    public:

        // Constructor & Deconstructor
        MinesweeperView();
        ~MinesweeperView();

        /// <summary>
        /// Draw function that displays the contents of the model
        /// </summary>
        /// <param name="model"></param>
        void draw(const MinesweeperModel& model);

        /// <summary>
        /// View window height
        /// </summary>
        /// <returns>integer</returns>
        static int windowW();

        /// <summary>
        /// View window width
        /// </summary>
        /// <returns>integer</returns>
        static int windowH();
    };

}