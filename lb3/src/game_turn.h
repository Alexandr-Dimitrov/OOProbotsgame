#ifndef GAME_TURN
#define GAME_TURN

#include "./lvlgenerators/lvl_data.h"
#include "enemy_ai.h"
#include "render_data.h"
#include "game_command.h"
#include "save_mapper.h"

#include <vector>
#include <random>
#include <memory>

class GameTurn {
    
private:
    std::unique_ptr<Field> _field;
    std::unique_ptr<EnemyAI> _enemy_ai;
    SaveMapper _mapper;
    
    Robot &_player;
    std::vector<std::unique_ptr<Robot>> _enemies;
    std::vector<std::unique_ptr<Factory>> _factorys;
    
    int _current_speed;
    int _player_lvl;

    std::mt19937 _rnd{std::random_device{}()};

    void spawn_player(Robot &player, std::pair<int, int> pos);
    void spawn_enemies(std::vector<EnemyData> &enemies);
    void spawn_factorys(std::vector<FactoryData> &factories);
    bool factory_check_spawn(Cell *cell);
    
    void factory_spawn_robot(Cell *left_up);
    
public:
    enum GameReturn {
	INVALID,
	CONTINUE,
	TURN_END,
	LOOSE,
	WIN,
	MENU,
	EXIT
    };
    
    GameTurn(LVLData &data, Robot &player);
    GameTurn(SaveData &data, Robot &player, bool &loaded);
    ~GameTurn() = default;

    bool is_game_end();
    RenderData get_render_data();
    SaveData get_save_data();
    bool load_save_data(SaveData &data);

    void regenerate_mp();
    void start_player_turn();
    GameReturn player_turn(GameCommand &data);
    void enemy_turn();
    void cleanup_enemys();
    GameReturn end_check();
    bool needs_ability();
    void player_new_ability(Ability::Type which_abil);
};

#endif
