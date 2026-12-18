#include "game_controller.h"

#include <iostream>

GameController::GameController()
    : _input(),
      _visualise(),
      _save()
{}

bool GameController::load_save(SaveData &data) {
    return _save.load(data, "save.txt");
}

GameController::MenuCommand GameController::input_main_menu() {
    std::string s;
    while (true) {
        std::cout << "=== MENU ===" << std::endl
                  << "1. New game" << std::endl
                  << "2. Load game" << std::endl
                  << "3. Exit" << std::endl;
        std::getline(std::cin, s);
        if (s == "1") return NEW_GAME;
        if (s == "2") return LOAD_GAME;
        if (s == "3") return EXIT;
        std::cout << "Wrong input." << std::endl;
    }
}

GameController::MenuCommand GameController::input_game_menu() {
    std::string s;
    while (true) {
        std::cout << "=== GAME MENU ===" << std::endl
                  << "1. Continue" << std::endl
                  << "2. Save game" << std::endl
                  << "3. Load game" << std::endl
                  << "4. Exit" << std::endl;
        std::getline(std::cin, s);
        if (s == "1") return CONTINUE;
        if (s == "2") return SAVE_GAME;
        if (s == "3") return LOAD_GAME;
        if (s == "4") return EXIT;
        std::cout << "Wrong input." << std::endl;
    }
}

GameTurn::GameReturn GameController::run_level(GameTurn &game_turn, bool first_level, int &current_level, int &levels_count, bool loaded) {
    if (first_level) {
        Ability::Type ability = _input.input_ability();
        game_turn.player_new_ability(ability);
    }
    _visualise.reset_lvl();
    while (true) {
        if (not loaded)
            game_turn.start_player_turn();
        loaded = false;
        _visualise.print_all(game_turn.get_render_data());
        while (true) {
            GameCommand command = _input.input_turn();
            if (command.action == GameCommand::CHANGE_VIEW) {
                _visualise.change_mode();
                _visualise.print_all(game_turn.get_render_data());
                continue;
            }
            GameTurn::GameReturn result = game_turn.player_turn(command);
            if (result == GameTurn::INVALID) {
                std::cout << "Wrong move!" << std::endl;
                continue;
            }
            if (result == GameTurn::MENU) {
                switch (input_game_menu()) {
                case CONTINUE:
                    continue;
                case SAVE_GAME: {
                    SaveData data = game_turn.get_save_data();
                    data.current_level = current_level;
                    data.levels_count = levels_count;
                    if (_save.save(data, "save.txt"))
                        std::cout << "Game saved" << std::endl;
                    else
                        std::cout << "Failed to save game" << std::endl;
                    continue;
                }
                case LOAD_GAME: {
                    SaveData data;
                    if (not _save.load(data, "save.txt")) {
                        std::cout << "Failed to load game" << std::endl;
                        continue;
                    }
                    if (not game_turn.load_save_data(data)) {
                        std::cout << "Failed to restore game" << std::endl;
                        continue;
                    }
                    current_level = data.current_level;
                    levels_count = data.levels_count;
                    _visualise.reset_lvl();
                    _visualise.print_all(game_turn.get_render_data());
                    std::cout << "Game loaded" << std::endl;
                    continue;
                }
                case EXIT:
                    return GameTurn::EXIT;
                }
            }
            _visualise.print_all(game_turn.get_render_data());
            while (game_turn.needs_ability()) {
                game_turn.player_new_ability(_input.input_ability());
            }
            if (result == GameTurn::TURN_END)
                break;
        }
	
        game_turn.cleanup_enemys();
        game_turn.enemy_turn();
        game_turn.cleanup_enemys();
        game_turn.regenerate_mp();
        GameTurn::GameReturn result = game_turn.end_check();
        if (result != GameTurn::CONTINUE)
            return result;
    }
}
