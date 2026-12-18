#include "player_input.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <set>

PlayerInput::PlayerInput() {
    if (not load_controls()) {
        std::cout << "Failed to load controls.txt, using default controls" << std::endl;
        set_default_controls();
    }
}

void PlayerInput::set_default_controls() {
    _keys["MOVE_UP"] = 'w';
    _keys["MOVE_DOWN"] = 's';
    _keys["MOVE_LEFT"] = 'a';
    _keys["MOVE_RIGHT"] = 'd';
    _keys["USE_ABILITY"] = 'q';
    _keys["USE_ITEM"] = 'i';
    _keys["CHANGE_VIEW"] = 'v';
    _keys["MENU"] = 'm';
    _keys["ABILITY_PUNCH"] = '1';
    _keys["ABILITY_RANGE"] = '2';
    _keys["ABILITY_HEAL"] = '3';
    _keys["ABILITY_TELEPORT"] = '4';
}

bool PlayerInput::load_controls() {
    std::ifstream file("controls.txt");
    if (not file.is_open())
        return false;
    std::set<std::string> commands = {
        "MOVE_UP", "MOVE_DOWN", "MOVE_LEFT", "MOVE_RIGHT", "USE_ABILITY", "USE_ITEM", "CHANGE_VIEW", "MENU", "ABILITY_PUNCH", "ABILITY_RANGE", "ABILITY_HEAL", "ABILITY_TELEPORT"
    };
    std::map<std::string, char> keys;
    std::set<char> used_keys;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string command;
        std::string key;
        if (not (ss >> command) || not (ss >> key))
            return false;
        if (not commands.count(command) || key.size() != 1)
	    return false;
        char k = std::tolower(key[0]);
        if (keys.count(command) || used_keys.count(k))
            return false;
        keys[command] = k;
        used_keys.insert(k);
    }
    if (keys.size() != commands.size())
	return false;
    _keys = keys;
    return true;
}

GameCommand PlayerInput::input_turn() {
    GameCommand data;
    std::string str;
    while (true) {
	std::cout << "["
		  << char(toupper(_keys.at("MOVE_UP"))) << "/"
		  << char(toupper(_keys.at("MOVE_LEFT"))) << "/"
		  << char(toupper(_keys.at("MOVE_DOWN"))) << "/"
		  << char(toupper(_keys.at("MOVE_RIGHT")))
		  << "] - Move. ["
		  << char(toupper(_keys.at("USE_ABILITY")))
		  << "] - Ability. ["
		  << char(toupper(_keys.at("USE_ITEM")))
		  << "] - Item. ["
		  << char(toupper(_keys.at("CHANGE_VIEW")))
		  << "] - View Mode. ["
		  << char(toupper(_keys.at("MENU")))
		  << "] - Menu: ";
	std::getline(std::cin, str);
	char q = std::tolower(str[0]);
	if (q == _keys.at("MOVE_UP")) {
	    data.point.second = -1;
	    data.action = GameCommand::MOVE;
	    break;
	} else if (q == _keys.at("MOVE_DOWN")) {
	    data.point.second = 1;
	    data.action = GameCommand::MOVE;
	    break;
	} else if (q == _keys.at("MOVE_LEFT")) {
	    data.point.first = -1;
	    data.action = GameCommand::MOVE;
	    break;
	} else if (q == _keys.at("MOVE_RIGHT")) {
	    data.point.first = 1;
	    data.action = GameCommand::MOVE;
	    break;
	} else if (q == _keys.at("USE_ABILITY")) {
	    data.action = GameCommand::USE_ABILITY;
	    data.ability = input_ability();
	    if (data.ability == Ability::RANGE_ATTACK ||
		data.ability == Ability::TELEPORT) {
		data.point = input_point();
	    }
	    break;
	} else if (q == _keys.at("USE_ITEM")) {
	    data.action = GameCommand::USE_ITEM;
	    std::cout << "Enter item index: ";
	    std::getline(std::cin, str);
	    std::istringstream ss(str);
	    ss >> data.item_index;
	    break;
	} else if (q == _keys.at("CHANGE_VIEW")) {
	    data.action = GameCommand::CHANGE_VIEW;
	    break;
	} else if (q == _keys.at("MENU")) {
	    data.action = GameCommand::MENU;
	    break;
	} else {
	    std::cout << "Wrong data input" << std::endl;
	}
    }
    return data;
}

Ability::Type PlayerInput::input_ability() {
    std::string str;
    while (true) {
        std::cout << "Choose ability: "
                  << _keys.at("ABILITY_PUNCH")    << " - punch around, "
                  << _keys.at("ABILITY_RANGE")    << " - range attack, "
                  << _keys.at("ABILITY_HEAL")     << " - heal, "
                  << _keys.at("ABILITY_TELEPORT") << " - teleport: ";
	std::getline(std::cin, str);
        char q = std::tolower(str[0]);
        if (q == _keys.at("ABILITY_PUNCH"))
            return Ability::PUNCH_AROUND;
        if (q == _keys.at("ABILITY_RANGE"))
            return Ability::RANGE_ATTACK;
        if (q == _keys.at("ABILITY_HEAL"))
            return Ability::HEAL;
        if (q == _keys.at("ABILITY_TELEPORT"))
            return Ability::TELEPORT;
        std::cout << "Wrong ability" << std::endl;
    }
}

std::pair<int, int> PlayerInput::input_point() {
    std::cout << "Enter point: x, y: ";
    std::string str;
    std::getline(std::cin, str);
    std::istringstream ss(str);
    std::pair<int, int> point;
    ss >> point.first >> point.second;
    return point;
}
