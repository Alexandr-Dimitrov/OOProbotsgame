#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "player_input.h"
#include "visualise.h"
#include "game_turn.h"
#include "save.h"

class GameController {
    
private:
    PlayerInput _input;
    Visualise _visualise;
    Save _save;

public:
    enum MenuCommand {
	CONTINUE,
        NEW_GAME,
	SAVE_GAME,
        LOAD_GAME,
        EXIT
    };

    MenuCommand input_main_menu();
    MenuCommand input_game_menu();
    bool load_save(SaveData &data);
    GameController();
    GameTurn::GameReturn run_level(GameTurn &game_turn, bool first_level, int &current_level, int &levels_count, bool loaded = false);
    
};

#endif
