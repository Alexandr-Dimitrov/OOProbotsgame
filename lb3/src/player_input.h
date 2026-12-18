#ifndef PLAYER_INPUT
#define PLAYER_INPUT

#include "abilities/ability.h"
#include "game_command.h"

#include <map>
#include <string>
#include <utility>

class PlayerInput {
    
private:
    std::map<std::string, char> _keys;
    void set_default_controls();
    bool load_controls();
    
public:
    PlayerInput();
    GameCommand input_turn();
    Ability::Type input_ability();
    std::pair<int, int> input_point();
    
};

#endif
