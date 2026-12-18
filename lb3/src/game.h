#ifndef GAME_H
#define GAME_H

#include "game_controller.h"
#include "save_data.h"

template <typename LVLGenerator>
class Game {

private:
    LVLGenerator _generator;
    GameController _controller;
    int _lvlcount;

public:
    Game(int lvlcount);
    ~Game() = default;
    void run();
    void run(SaveData &data);
    
    void show_main_menu();
};

#include "game.tpp"

#endif
