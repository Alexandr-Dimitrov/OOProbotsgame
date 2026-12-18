#include "teleport.h"
#include "../field.h"

void Teleport::use(Robot *caster, Cell *cell, Field *field) {
    caster->set_mp(caster->get_mp() - cost());
    field->move_robot(caster, cell);
}

Ability::Type Teleport::get_type() {
    return Ability::TELEPORT;
}

bool Teleport::can_use(Robot *caster, Cell *cell, Field *field) {
    Cell *caster_cell = field->cell_from_robot(caster);
    if (not cell || cell->get_impass() || field->factory_from_cell(cell) || field->robot_from_cell(cell) ||
	(caster_cell->dist(cell) > 5))
	return false;
    return true;
}

int Teleport::cost() { return std::max(1, 6 - _lvl); }

void Teleport::lvl_up() { _lvl++; }

int Teleport::get_level() { return _lvl; }
void Teleport::set_level(int level) { _lvl = level; }
