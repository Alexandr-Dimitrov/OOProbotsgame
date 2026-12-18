#include "buffattack.h"
#include "../robot.h"

std::string BuffAttack::get_name() { return "Buff Attack"; }
void BuffAttack::use(Robot *caster) { caster->add_status(Status::ATTACK_UP, 3); }
Item::Type BuffAttack::get_type() { return Type::BUFF_ATTACK; }
