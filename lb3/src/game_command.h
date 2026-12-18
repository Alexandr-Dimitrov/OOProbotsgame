#ifndef GAME_COMMAND_H
#define GAME_COMMAND_H

#include "./abilities/ability.h"

#include <utility>

struct GameCommand {
    enum Action {
        NOTHING,
        MOVE,
        USE_ABILITY,
        USE_ITEM,
	CHANGE_VIEW,
        MENU
    };

    Action action = NOTHING;
    std::pair<int, int> point = {0, 0};
    Ability::Type ability;
    int item_index = -1;
};

#endif
