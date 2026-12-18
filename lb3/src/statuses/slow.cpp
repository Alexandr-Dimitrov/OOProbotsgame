#include "slow.h"

void Slow::update(Robot *r, int value) { _turns_left += 1; }
Status::Type Slow::get_type() { return SLOW; }
bool Slow::can_move() {
    if (_turns_left == 0)
	return true;
    return false;
}
bool Slow::can_use_ability() { return true; }
void Slow::turn_end(Robot *r) {
    if (_turns_left > 0) _turns_left--;
}
int Slow::change_damage(int damage) { return damage; }
void Slow::reset() {
    _turns_left = 0;
}
int Slow::get_save_value() { return _turns_left; }
void Slow::set_save_value(int value) { _turns_left = value; }
