#include "punch_around.h"
#include "../field.h"

void PunchAround::use(Robot *caster, Cell *cell, Field *field) {
    caster->set_mp(caster->get_mp() - cost());
    Cell *caster_cell = field->cell_from_robot(caster);

    int range = _lvl;
    for (int x = -range; x <= range; x++) {
	for (int y = -range; y <= range; y++) {
	    if (x == 0 && y == 0) continue;
	    Cell *cell = field->get_cell(caster_cell->x() + x, caster_cell->y() + y);
	    if (not cell) continue;

	    Robot *r = field->robot_from_cell(cell);
	    if (r && caster->is_player() != r->is_player()) {
		caster->deal_damage(r, 3);
		r->add_status(Status::OVERLOADING, 5);
	    }
	}	
    }
}

Ability::Type PunchAround::get_type() {
    return Ability::PUNCH_AROUND;
}

bool PunchAround::can_use(Robot *caster, Cell *cell, Field *field) {
    return true;
}

int PunchAround::cost() { return 3; }

void PunchAround::lvl_up() { _lvl++; }

int PunchAround::get_level() { return _lvl; }
void PunchAround::set_level(int level) { _lvl = level; }
