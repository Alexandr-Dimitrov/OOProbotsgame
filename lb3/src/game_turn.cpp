#include "game_turn.h"

#include <iostream>
#include <algorithm>
#include <memory>

GameTurn::GameTurn(LVLData &data, Robot &player)
    : _field(std::make_unique<Field>(data.width, data.height, data.cells)),
      _enemy_ai(std::make_unique<EnemyAI>(_field.get())),
      _player(player),
      _player_lvl(_player.get_level())
{
    spawn_player(player, data.player_pos);
    spawn_enemies(data.enemies);
    spawn_factorys(data.factories);
}

GameTurn::GameTurn(SaveData &data, Robot &player, bool &loaded)
    : _player(player)
{
    loaded = load_save_data(data);
}

void GameTurn::spawn_player(Robot &player, std::pair<int, int> pos) {
    _field->move_robot(&_player, _field->get_cell(pos.first, pos.second));
    player.set_mp(player.get_max_mp());
    player.clear_statuses();
}

void GameTurn::spawn_enemies(std::vector<EnemyData> &enemies) {
    for (auto enemy : enemies) {
	std::uniform_int_distribution<int> roll(0, 1);
	std::unique_ptr<Robot> robot = std::make_unique<Robot>(enemy.hp, enemy.attack, enemy.mp, 1, 1, 3, false);
	robot->add_ability(roll(_rnd) == 0 ? Ability::TELEPORT : Ability::HEAL);
	_field->move_robot(robot.get(), _field->get_cell(enemy.x, enemy.y));
	_enemies.push_back(std::move(robot));
    }
}

void GameTurn::spawn_factorys(std::vector<FactoryData> &factories) {
    for (auto enemy : factories) {
	std::unique_ptr<Factory> factory = std::make_unique<Factory>(_field->get_cell(enemy.x, enemy.y), 12);
	_field->place_factory(factory.get(), _field->get_cell(enemy.x, enemy.y));
	_factorys.push_back(std::move(factory));
    }
}

void GameTurn::start_player_turn() {
    _current_speed = _player.get_speed();
}

GameTurn::GameReturn GameTurn::player_turn(GameCommand &data) {
    Cell *old_cell = _field->cell_from_robot(&_player);
    Cell *new_cell = nullptr;
    Ability *ability;

    switch (data.action) {
    case GameCommand::MENU:
	return GameReturn::MENU;
    case GameCommand::MOVE:
	new_cell = _field->get_cell(old_cell->x() + data.point.first, old_cell->y() + data.point.second);
	if (not new_cell || new_cell->get_impass() || _field->factory_from_cell(new_cell)) {
	    return GameReturn::INVALID;
	}
	if (new_cell->get_busy()) {
	    Robot *r = _field->robot_from_cell(new_cell);
	    _player.act(r);
	    std::cout << "Attacked robot has [" << r->get_hp() << "/" << r->get_max_hp() << "] HP." << std::endl;
	    _current_speed = 0;
	} else {
	    if (_player.can_move()) {
		_field->move_robot(&_player, new_cell);
		_current_speed -= new_cell->get_pass_level();
	    } else {
		_current_speed = 0;
	    }
	}
	break;
    case GameCommand::USE_ABILITY:
	new_cell = _field->get_cell(old_cell->x() + data.point.first, old_cell->y() + data.point.second);
	if (not new_cell || new_cell->get_impass() || _field->factory_from_cell(new_cell)) {
	    return GameReturn::INVALID;
	}
	ability = _player.get_ability(data.ability);
	if (not ability) {
	    return GameReturn::INVALID;
	}
	if (_player.can_use_ability())
	    ability->use(&_player, new_cell, _field.get());
	break;
    case GameCommand::USE_ITEM:
	if (not _player.has_item(data.item_index)) {
	    return GameReturn::INVALID;
	}
	_player.use_item(data.item_index);
	break;
    }
    
    if (_current_speed <= 0) {
	_player.turn_end();
	return GameReturn::TURN_END;
    }
    
    return GameReturn::CONTINUE;
}

bool GameTurn::needs_ability() {
    if (_player_lvl < _player.get_level()) {
        _player_lvl++;
        return true;
    }
    return false;
}

void GameTurn::player_new_ability(Ability::Type which_abil) {
    _player.add_ability(which_abil);
}

RenderData GameTurn::get_render_data() {
    int width = _field->get_width(), height = _field->get_height();
    RenderData data;
    data.grid.resize(height, std::vector<RenderData::CellVis>(width));
    for (int y = 0; y < height; y++) {
	for (int x = 0; x < width; x++) {
	    Cell *cell = _field->get_cell(x, y);
	    Robot* robot = _field->robot_from_cell(cell);
	    Factory *factory = _field->factory_from_cell(cell);
	    data.grid[y][x].is_unpass = cell->get_impass();
	    data.grid[y][x].is_robot = robot != nullptr;
	    data.grid[y][x].is_factory = factory != nullptr;
	    data.grid[y][x].is_player = robot == nullptr ? false : robot->is_player();
	    data.grid[y][x].has_status = cell->has_status();
	}
    }
    Cell *player_cell = _field->cell_from_robot(&_player);
    data.player_pos.first = player_cell->x();
    data.player_pos.second = player_cell->y();
    data.cur_speed = _current_speed;
    data.speed = _player.get_speed();
    data.attack = _player.get_attack();
    data.hp = _player.get_hp();
    data.maxhp = _player.get_max_hp();
    data.mp = _player.get_mp();
    data.maxmp = _player.get_max_mp();
    data.xp = _player.get_xp();
    data.xplimit = _player.get_xp_limit();
    data.vis = _player.get_visibility();
    auto &items = _player.get_inventory();
    for (auto &i : items) {
	data.items_names.push_back(i->get_name());
    }
    return data;
}

SaveData GameTurn::get_save_data() {
    SaveData data;
    data.field = _mapper.save_field(_field.get());
    data.robots.push_back(_mapper.save_robot(&_player, _field->cell_from_robot(&_player)));
    for (auto &enemy : _enemies) {
        Cell *cell = _field->cell_from_robot(enemy.get());
        data.robots.push_back(_mapper.save_robot(enemy.get(), cell));
    }
    for (auto &factory : _factorys) {
        data.factorys.push_back(_mapper.save_factory(factory.get()));
    }
    data.current_speed = _current_speed;
    data.player_lvl = _player_lvl;
    return data;
}

bool GameTurn::load_save_data(SaveData &data) {
    auto new_field = _mapper.load_field(data.field);
    if (not new_field)
        return false;
    std::vector<std::unique_ptr<Factory>> new_factorys;
    for (auto &saved_factory : data.factorys) {
        auto factory = _mapper.load_factory(saved_factory, new_field.get());
        if (not factory)
            return false;
        new_field->place_factory(factory.get(), factory->get_cell());
        new_factorys.push_back(std::move(factory));
    }
    std::unique_ptr<Robot> new_player;
    std::vector<std::unique_ptr<Robot>> new_enemies;
    for (auto &saved_robot : data.robots) {
        Cell *cell = new_field->get_cell(saved_robot.cell.x, saved_robot.cell.y);
        if (not cell || cell->get_impass() || cell->get_busy())
            return false;
        auto robot = _mapper.load_robot(saved_robot);
        if (not robot)
            return false;
        if (saved_robot.isplayer) {
            if (new_player)
                return false;
            new_player = std::move(robot);
            new_field->place_robot(&_player, cell);
        } else {
            new_field->place_robot(robot.get(), cell);
            new_enemies.push_back(std::move(robot));
        }
    }
    if (not new_player || data.current_speed <= 0 || data.current_speed > new_player->get_speed())
        return false;

    auto new_enemy_ai = std::make_unique<EnemyAI>(new_field.get());
    _player = std::move(*new_player);
    _field = std::move(new_field);
    _enemy_ai = std::move(new_enemy_ai);
    _enemies = std::move(new_enemies);
    _factorys = std::move(new_factorys);
    _current_speed = data.current_speed;
    _player_lvl = data.player_lvl;
    return true;
}

void GameTurn::regenerate_mp() {
    for (auto &robot : _enemies)
	robot->set_mp(robot->get_mp() + robot->get_max_mp() / 2);
    _player.set_mp(_player.get_mp() + _player.get_max_mp() / 2);
}

void GameTurn::enemy_turn() {
    for (auto &robot : _enemies) {
	_enemy_ai->enemy_turn(robot.get());
    }
    for (auto &factory : _factorys) {
	if (factory->tick())
	    factory_spawn_robot(factory->get_cell());
    }
}

void GameTurn::factory_spawn_robot(Cell *left_up) {
    std::vector<std::pair<int, int>> spawn_delta = {
	{-1, -1}, { 0, -1}, { 1, -1}, { 2, -1},
	{-1,  0},                     { 2,  0},
	{-1,  1},                     { 2,  1},
	{-1,  2}, { 0,  2}, { 1,  2}, { 2,  2}
    };
    std::shuffle(spawn_delta.begin(), spawn_delta.end(), _rnd);
    for (auto delta : spawn_delta) {
	Cell *cell = _field->get_cell(left_up->x() + delta.first, left_up->y() + delta.second);
	if (cell && not cell->get_busy() && not cell->get_impass()) {
	    std::unique_ptr<Robot> robot = std::make_unique<Robot>(6, 2, 5, 2, 2, 3, false);
	    std::uniform_int_distribution<int> roll(0, 1);
	    robot->add_ability(roll(_rnd) == 0 ? Ability::TELEPORT : Ability::HEAL);
	    _field->move_robot(robot.get(), cell);
	    _enemies.push_back(std::move(robot));
	    return;
	}
    }
}

void GameTurn::cleanup_enemys() {
    for (auto i = _enemies.begin(); i != _enemies.end(); ) {
	Robot *r = i->get();
	if (r->get_hp() <= 0) {
	    _field->remove_robot(r);
	    i = _enemies.erase(i);
	} else i++;
    }
}

GameTurn::GameReturn GameTurn::end_check() {
    if(_enemies.empty()) {
	std::cout << "Level passed!" << std::endl;
	return GameReturn::WIN;
    }
    if(_player.get_hp() == 0) {
	std::cout << "You lose!" << std::endl;
	return GameReturn::LOOSE;
    }

    return GameReturn::CONTINUE;
}
