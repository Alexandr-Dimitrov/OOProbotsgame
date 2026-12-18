#include "burning.h"
#include "../robot.h"

Burning::Burning(int turns)
    :_turns_amout(turns)
{}

void Burning::update(Robot *r, int value) { _turns_left += _turns_amout; }
Status::Type Burning::get_type() { return BURNING; }
bool Burning::can_move() { return true; }
bool Burning::can_use_ability() { return true; }
void Burning::turn_end(Robot *r) {
    if (_turns_left == 0)
	return;
    _turns_left--;
    r->set_hp(r->get_hp() - _damage);
}
int Burning::change_damage(int damage) { return damage; }
void Burning::reset() {
    _turns_left = 0;
}
int Burning::get_save_value() { return _turns_left; }
void Burning::set_save_value(int value) { _turns_left = value; }
