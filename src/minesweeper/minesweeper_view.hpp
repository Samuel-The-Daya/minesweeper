#pragma once
#include "raylib.h"
#include "minesweeper_model.hpp"
#include "view.hpp"
#include <cassert> // assert()

namespace Minesweeper {

    class MinesweeperView : public Base::View {
    private:

        Texture2D bomb;
        Texture2D hidden;
        Texture2D revealed;
        Texture2D detonated;

        Texture2D flag;
        Texture2D wrongFlag;
        Texture2D confused;

        Texture2D one;
        Texture2D two;
        Texture2D three;
        Texture2D four;
        Texture2D five;
        Texture2D six;
        Texture2D seven;
        Texture2D eight;

        Texture2D happy;
        Texture2D solved;
        Texture2D worried;
        Texture2D sad;

        Texture2D boardCover;
        Texture2D pause;
        Texture2D play;
        Texture2D undo;
        Texture2D replay;
        Texture2D stop;
        Texture2D leave;

        Font font;

    public:

        MinesweeperView();
        ~MinesweeperView();

        void draw(const MinesweeperModel& model);

        static int windowW();
        static int windowH();
    };

}