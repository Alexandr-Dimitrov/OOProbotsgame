#include "overloading.h"

void Overloading::update(Robot *r, int value) { _is_active = true; }
Status::Type Overloading::get_type() { return OVERLOADING; }
bool Overloading::can_move() { return true; }
bool Overloading::can_use_ability() {
    if (not _is_active)
	return true;
    _is_active = false;
    return false;
}
void Overloading::turn_end(Robot *r) {}
int Overloading::change_damage(int damage) { return damage; }
void Overloading::reset() { _is_active = false; }
int Overloading::get_save_value() { return _is_active; }
void Overloading::set_save_value(int value) { _is_active = value; }
