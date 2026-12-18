#include "range_attack.h"
#include "../field.h"

void RangeAttack::use(Robot *caster, Cell *cell, Field *field) {
    caster->set_mp(caster->get_mp() - cost());
    Robot *r = field->robot_from_cell(cell);
    if (r) {
	caster->deal_damage(r, _lvl);
	r->add_status(Status::BURNING, 5);
    }
}

Ability::Type RangeAttack::get_type() {
    return Ability::RANGE_ATTACK;
}

bool RangeAttack::can_use(Robot *caster, Cell *cell, Field *field) {
    Cell *caster_cell = field->cell_from_robot(caster);
    if (not cell || cell->get_impass() || field->factory_from_cell(cell) || not field->robot_from_cell(cell) ||
	(caster_cell->dist(cell) > 3))
	return false;
    return true;
}

int RangeAttack::cost() { return 3; }

void RangeAttack::lvl_up() { _lvl++; }

int RangeAttack::get_level() { return _lvl; }
void RangeAttack::set_level(int level) { _lvl = level; }
