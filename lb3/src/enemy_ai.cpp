#include "enemy_ai.h"
#include <algorithm>
#include <cmath>

EnemyAI::EnemyAI(Field *field) 
    : _field(field)
{}

void EnemyAI::enemy_turn(Robot* enemy) {
    int speed = enemy->get_speed();
    while (speed > 0) {
	std::vector<Cell*> scanned = scan_visible(_field->cell_from_robot(enemy), enemy->get_visibility());
	if (scanned.empty()) {
	    enemy->turn_end();
	    return;
	}
	std::vector<Robot*> robots = find_robots(scanned);
	Robot *player = find_player(robots);

	try_to_heal(enemy);
	if (player) {
	    try_to_teleport(scanned, enemy, player);
	    move_to_player(enemy, player, speed);
	} else if (heal_act_robot(enemy, robots)) {
	    speed = 0;
	} else {
	    move_random(enemy, speed);
	}
    }
    enemy->turn_end();
}

std::vector<Cell*> EnemyAI::scan_visible(Cell *pos, int visibility) {
    std::vector<Cell*> scanned;
    for (Cell *cell : _field->get_passable_cells()) {
	if (pos->dist(cell) <= visibility)
	    scanned.push_back(cell);
    }
    return scanned;
}

std::vector<Robot*> EnemyAI::find_robots(std::vector<Cell*> &cells) {
    std::vector<Robot*> robots;
    for (Cell *cell : cells) {
	Robot *robot = _field->robot_from_cell(cell);
	if (robot)
	    robots.push_back(robot);
    }
    return robots;
}

Robot* EnemyAI::find_player(std::vector<Robot*> &robots) {
    for (Robot *robot : robots) {
	if (robot->is_player())
	    return robot;
    }
    return nullptr;
}

void EnemyAI::try_to_heal(Robot *enemy) {
    Ability *ability = enemy->get_ability(Ability::HEAL);
    if (not ability || enemy->get_mp() < ability->cost())
	return;
    while (true) {
	if (enemy->get_mp() < ability->cost() || enemy->get_hp() == enemy->get_max_hp())
	    return;
	ability->use(enemy, nullptr, _field);
    }
}

void EnemyAI::try_to_teleport(std::vector<Cell*> &scanned, Robot *enemy, Robot *player) {
    Ability *ability = enemy->get_ability(Ability::TELEPORT);
    if (not ability || enemy->get_mp() < ability->cost())
	return;
    
    std::pair<int, int> deltas[4] = { {0, 1}, {0, -1}, {1,  0}, {-1, 0} };
    Cell *enemy_cell = _field->cell_from_robot(enemy);
    Cell *player_cell = _field->cell_from_robot(player);
    if (enemy_cell->dist(player_cell) == 1.0)
	return;
    
    for (auto delta : deltas) {
	Cell *temp = _field->get_cell(player_cell->x() + delta.first, player_cell->y() + delta.second);
	if (ability->can_use(enemy, temp, _field)) {
	    ability->use(enemy, temp, _field);
	    break;
	}
    }
}

void EnemyAI::move_to_player(Robot *enemy, Robot *player, int &speed) {
    std::pair<int, int> deltas[4] = { {0, 1}, {0, -1}, {1,  0}, {-1, 0} };
    Cell *enemy_cell = _field->cell_from_robot(enemy);
    Cell *player_cell = _field->cell_from_robot(player);
    Cell *closer = enemy_cell;
    float best_range = closer->dist(player_cell);
    
    for (auto delta : deltas) {
	Cell *temp = _field->get_cell(enemy_cell->x() + delta.first, enemy_cell->y() + delta.second);
	if (not temp)
	    continue;
	float new_range = temp->dist(player_cell);
	if (temp == player_cell) {
	    enemy->act(player);
	    speed = 0;
	    return;
	} else if (new_range < best_range && not temp->get_busy() && not temp->get_impass()) {
	    best_range = new_range;
	    closer = temp;
	}
    }
    if (enemy->can_move()) {
	_field->move_robot(enemy, closer);
	speed -= closer->get_pass_level();
    } else {
	speed = 0;
    }
}

bool EnemyAI::heal_act_robot(Robot* enemy, std::vector<Robot*> &robots) {
    std::pair<int, int> deltas[4] = { {0, 1}, {0, -1}, {1,  0}, {-1, 0} };
    Cell *enemy_cell = _field->cell_from_robot(enemy);
    for (auto delta : deltas) {
	Cell *temp = _field->get_cell(enemy_cell->x() + delta.first, enemy_cell->y() + delta.second);
	if (not temp)
	    continue;
	Robot *robot = _field->robot_from_cell(temp);
	if (robot && robot->get_hp() != robot->get_max_hp() && robot != enemy) {
	    enemy->act(robot);
	    return true;
	}
    }
    return false;
}

void EnemyAI::move_random(Robot* enemy, int &speed) {
    std::pair<int, int> deltas[4] = { {0, 1}, { 0, -1}, {1,  0}, {-1, 0} };
    Cell *enemy_cell = _field->cell_from_robot(enemy);
    std::shuffle(deltas, deltas + 4, _rnd);
    for (auto delta : deltas) {
	Cell *temp = _field->get_cell(enemy_cell->x() + delta.first, enemy_cell->y() + delta.second);
	if (temp && not temp->get_busy() && not temp->get_impass()) {
	    if (enemy->can_move()) {
		_field->move_robot(enemy, temp);
		speed -= temp->get_pass_level();
	    } else {
		speed = 0;
	    }
	    return;
	}
    }
    speed = 0;
}
