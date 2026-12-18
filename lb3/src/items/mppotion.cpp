#include "mppotion.h"
#include "../robot.h"

std::string MPPotion::get_name() { return "MP Potion"; }
void MPPotion::use(Robot *caster) { caster->set_mp(caster->get_mp() + 10); }
Item::Type MPPotion::get_type() { return Type::MP_POTION; }
