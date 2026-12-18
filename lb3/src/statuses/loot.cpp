#include "loot.h"
#include "../items/item.h"
#include "../robot.h"

#include <vector>
#include <algorithm>

void Loot::update(Robot *r, int value) {
    if (r->is_player()) {
	std::vector<Item::Type> items = {Item::HP_POTION, Item::MP_POTION, Item::BUFF_ATTACK};
	std::shuffle(items.begin(), items.end(), _rnd);
	r->add_item(items[0]);
    }
}
Status::Type Loot::get_type() { return LOOT; }
bool Loot::can_move() { return true; }
bool Loot::can_use_ability() { return true; }
void Loot::turn_end(Robot *r) {}
int Loot::change_damage(int damage) { return damage; }
void Loot::reset() {}
int Loot::get_save_value() { return 0; }
void Loot::set_save_value(int value) { }
