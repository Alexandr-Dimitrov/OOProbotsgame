#include "hppotion.h"
#include "../robot.h"

std::string HPPotion::get_name() { return "HP Potion"; }
void HPPotion::use(Robot *caster) { caster->set_hp(caster->get_hp() + 10); }
Item::Type HPPotion::get_type() { return Type::HP_POTION; }

