#include "robot.h"

#include <algorithm>

Robot::Robot(int max_hp, int attack, int max_mp, int xp_limit, int speed, int vis, bool is_player, int level)
    : _max_hp(max_hp), _hp(max_hp), _attack(attack), _max_mp(max_mp), _mp(max_mp), _xp_limit(xp_limit), _speed(speed), _visibility(vis), _is_player(is_player), _lvl(level)
{
    _statuses.push_back(std::make_unique<Slow>());
    _statuses.push_back(std::make_unique<Overloading>());
    _statuses.push_back(std::make_unique<Burning>(2));
    _statuses.push_back(std::make_unique<Shield>());
    _statuses.push_back(std::make_unique<AttackUp>());
    _statuses.push_back(std::make_unique<Loot>());
}

void Robot::act(Robot *robot) {
    if (this->is_player() != robot->is_player())
	this->deal_damage(robot, this->get_attack());
    else
	robot->set_hp(robot->get_hp() + this->get_attack());
}

void Robot::deal_damage(Robot *robot, int damage) {
    for (auto &s : robot->_statuses) {
	damage = s->change_damage(damage);
    }
    robot->set_hp(robot->get_hp() - damage);
    if (robot->get_hp() == 0) {
	this->set_xp(this->get_xp() + 1);
    }
}

int Robot::get_hp() { return _hp; }
void Robot::set_hp(int v) {
    _hp = std::clamp(v, 0, _max_hp);
}

int Robot::get_max_hp() { return _max_hp; }
void Robot::set_max_hp(int v) {
    _max_hp = std::max(0, v);
    _hp = std::min(_hp, _max_hp);
}

int Robot::get_attack() { return _attack; }
void Robot::set_attack(int v) {
    _attack = std::max(0, v);
}

int Robot::get_mp() { return _mp; }
void Robot::set_mp(int v) {
    _mp = std::clamp(v, 0, _max_mp);
}

int Robot::get_max_mp() { return _max_mp; }
void Robot::set_max_mp(int v) {
    _max_mp = std::max(0, v);
    _mp = std::min(_mp, _max_mp);
}

int Robot::get_xp() { return _xp; }
void Robot::set_xp(int v) {
    _xp = std::max(0, v);
    while (_xp >= _xp_limit) {
	_xp -= _xp_limit;
	_xp_limit += 1;
	_lvl++;

	_max_hp += 2;
	_hp += 2;
	_attack += 1;
	_max_mp += 2;
	_mp += 2;
    }
}

int Robot::get_xp_limit() { return _xp_limit; }
void Robot::set_xp_limit(int v) {
    _xp_limit = std::max(1, v);
}

int Robot::get_level() { return _lvl; }

int Robot::get_speed() { return _speed; }
void Robot::set_speed(int v) {
    _speed = std::max(1, v);
}

int Robot::get_visibility() { return _visibility; }
void Robot::set_visibility(int v) {
    _visibility = std::max(1, v);
}

void Robot::add_ability(Ability::Type type) {
    Ability *ability = get_ability(type);
    if (ability) {
	ability->lvl_up();
    } else {
	std::unique_ptr<Ability> new_abil;
	switch (type) {
	case Ability::PUNCH_AROUND:
	    new_abil = std::make_unique<PunchAround>();
	    break;
	case Ability::RANGE_ATTACK:
	    new_abil = std::make_unique<RangeAttack>();
	    break;
	case Ability::HEAL:
	    new_abil = std::make_unique<Heal>();
	    break;
	case Ability::TELEPORT:
	    new_abil = std::make_unique<Teleport>();
	    break;
	}
	_abilities.push_back(std::move(new_abil));
    }
}

Ability* Robot::get_ability(Ability::Type type) {
    for (auto &a : _abilities) {
	if (a->get_type() == type) {
	    return a.get();
	}
    }
    return nullptr;
}

void Robot::add_status(Status::Type type, int value) {
    if (type == Status::NO_STATUS)
	return;
    for (auto &s : _statuses) {
	if (s->get_type() == type)
	    s->update(this, value);
    }
}

Status *Robot::get_status(Status::Type type) {
    for (auto &s : _statuses) {
        if (s->get_type() == type)
            return s.get();
    }
    return nullptr;
}

void Robot::clear_statuses() {
    for (auto &s : _statuses) {
        s->reset();
    }
}

void Robot::add_item(Item::Type type) {
    std::unique_ptr<Item> item;
    switch (type) {
    case Item::HP_POTION:
	item = std::make_unique<HPPotion>();
	break;
    case Item::MP_POTION:
	item = std::make_unique<MPPotion>();
	break;
    case Item::BUFF_ATTACK:
	item = std::make_unique<BuffAttack>();
	break;
    }
    _items.push_back(std::move(item));
}

bool Robot::has_item(int index) {
    return index >= 0 && index < _items.size();
}

void Robot::use_item(int index) {
    _items[index]->use(this);
    _items.erase(_items.begin() + index);
}

const std::vector<std::unique_ptr<Item>>& Robot::get_inventory() {
    return _items;
}

bool Robot::can_move() {
    for (auto &s : _statuses) {
	if (s->can_move() == false)
	    return false;
    }
    return true;
}

bool Robot::can_use_ability() {
    for (auto &s : _statuses) {
	if (s->can_use_ability() == false)
	    return false;
    }
    return true;
}

void Robot::turn_end() {
    for (auto &s : _statuses) {
	s->turn_end(this);
    }
}

bool Robot::is_player() { return _is_player; }

std::vector<Ability::Type> Robot::get_abilitys() {
    std::vector<Ability::Type> result;
    for (auto &ability : _abilities) {
        result.push_back(ability->get_type());
    }
    return result;
}

std::vector<Status::Type> Robot::get_statuses() {
    std::vector<Status::Type> result;
    for (auto &status : _statuses) {
        result.push_back(status->get_type());
    }
    return result;
}

std::vector<Item::Type> Robot::get_items() {
    std::vector<Item::Type> result;
    for (auto &item : _items) {
        result.push_back(item->get_type());
    }
    return result;
}
