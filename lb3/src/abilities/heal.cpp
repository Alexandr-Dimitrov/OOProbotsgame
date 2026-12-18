#include "heal.h"
#include "../field.h"

void Heal::use(Robot *caster, Cell *cell, Field *field) {
    caster->set_mp(caster->get_mp() - cost());
    int hp = caster->get_hp(), max_hp = caster->get_max_hp(), heal = _lvl;
    if (heal >= max_hp - hp) {
	caster->add_status(Status::SHIELD, heal - (max_hp - hp));
    }
    caster->set_hp(hp + heal);
}

Ability::Type Heal::get_type() {
    return Ability::HEAL;
}

bool Heal::can_use(Robot *caster, Cell *cell, Field *field) {
    if (caster->get_hp() == caster->get_max_hp())
	return false;
    return true;
}

int Heal::cost() { return 3; }

void Heal::lvl_up() { _lvl++; }

int Heal::get_level() { return _lvl; }
void Heal::set_level(int level) { _lvl = level; }
