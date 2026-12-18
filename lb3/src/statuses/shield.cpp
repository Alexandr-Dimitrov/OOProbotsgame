#include "shield.h"

void Shield::update(Robot *r, int value) { _shield_hp += value; }
Status::Type Shield::get_type() { return SHIELD; }
bool Shield::can_move() { return true; }
bool Shield::can_use_ability() { return true; }
void Shield::turn_end(Robot *r) {}

int Shield::change_damage(int damage) {
    if (_shield_hp == 0)
	return damage;
    
    _shield_hp -= damage;
    if (_shield_hp <= 0) {
	int dmg = -(_shield_hp);
	_shield_hp = 0;
	return dmg;
    } else {
	return 0;
    }
}

void Shield::reset() { _shield_hp = 0; }
int Shield::get_save_value() { return _shield_hp; }
void Shield::set_save_value(int value) { _shield_hp = value; }
