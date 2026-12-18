#include "attack_up.h"
#include "../robot.h"

void AttackUp::update(Robot *r, int value) {
    if (_turns_left == 0)
	r->set_attack(r->get_attack() + 3);
    _turns_left += value;
}
Status::Type AttackUp::get_type() { return ATTACK_UP; }
bool AttackUp::can_move() { return true; }
bool AttackUp::can_use_ability() { return true; }
void AttackUp::turn_end(Robot *r) {
    if (_turns_left > 0) {
	_turns_left--;
	if (_turns_left == 0)
	    r->set_attack(r->get_attack() - 3);
    }
}
int AttackUp::change_damage(int damage) { return damage; }
void AttackUp::reset() { _turns_left = 0; }
int AttackUp::get_save_value() { return _turns_left; }
void AttackUp::set_save_value(int value) { _turns_left = value; }
