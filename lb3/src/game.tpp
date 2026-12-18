#include <iostream>

template <typename LVLGenerator>
Game<LVLGenerator>::Game(int lvlcount)
    :  _lvlcount(lvlcount),
       _controller()
{}

template <typename LVLGenerator>
void Game<LVLGenerator>::show_main_menu() {
    switch (_controller.input_main_menu()) {
    case GameController::NEW_GAME:
	run();
	break;
    case GameController::LOAD_GAME: {
	SaveData data;
	if (_controller.load_save(data))
            run(data);
        else
            std::cout << "Failed to load game." << std::endl;
	break;
    }
    case GameController::EXIT:
	return;
    }
}

template <typename LVLGenerator>
void Game<LVLGenerator>::run() {
    Robot player(20, 3, 10, 3, 3, 5, true);
    int current_level = 1;
    while (current_level <= _lvlcount || _lvlcount == 0) {
	std::cout << "--- Level " << current_level << " ---\n";
	LVLData lvldata = _generator.generate(current_level);
	if (lvldata.fail) {
	    std::cout << "Failed to load/generate lvl" << std::endl;
	    break;
	}
	GameTurn game_turn(lvldata, player);
	GameTurn::GameReturn result = _controller.run_level(game_turn, current_level == 1, current_level, _lvlcount);
	if (result == GameTurn::LOOSE || result == GameTurn::EXIT)
	    break;
	current_level++;
    }
    std::cout << "--- GAME END ---" << std::endl;
}

template <typename LVLGenerator>
void Game<LVLGenerator>::run(SaveData &data) {
    Robot player(20, 3, 10, 3, 3, 5, true);
    int current_level = data.current_level;
    int levels_count = data.levels_count;
    bool from_save = true;
    while (current_level <= levels_count || levels_count == 0) {
        std::cout << "--- Level " << current_level << " ---\n";
        std::unique_ptr<GameTurn> game_turn;
        if (from_save) {
            bool loaded = false;
            game_turn = std::make_unique<GameTurn>(data, player, loaded);
            if (not loaded) {
                std::cout << "Failed to restore game" << std::endl;
                break;
            }
        } else {
            LVLData lvldata = _generator.generate(current_level);
            if (lvldata.fail) {
                std::cout << "Failed to load/generate lvl" << std::endl;
                break;
            }
            game_turn = std::make_unique<GameTurn>(lvldata, player);
        }
        GameTurn::GameReturn result = _controller.run_level(*game_turn, false, current_level, levels_count, from_save);
        from_save = false;
        if (result == GameTurn::LOOSE || result == GameTurn::EXIT)
            break;
        current_level++;
    }
    std::cout << "--- GAME END ---" << std::endl;
}
