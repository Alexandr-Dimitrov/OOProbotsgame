#ifndef ROBOT_H
#define ROBOT_H

#include "abilities/ability.h"
#include "abilities/punch_around.h"
#include "abilities/range_attack.h"
#include "abilities/heal.h"
#include "abilities/teleport.h"

#include "statuses/status.h"
#include "statuses/slow.h"
#include "statuses/overloading.h"
#include "statuses/burning.h"
#include "statuses/shield.h"
#include "statuses/attack_up.h"
#include "statuses/loot.h"

#include "items/item.h"
#include "items/hppotion.h"
#include "items/mppotion.h"
#include "items/buffattack.h"

#include <vector>
#include <memory>

class Robot {

private:
    int _hp, _max_hp;
    int _attack;
    int _mp, _max_mp;
    int _xp = 0, _xp_limit;
    int _lvl = 1;
    int _speed;
    int _visibility;
    bool _is_player;
    std::vector<std::unique_ptr<Ability>> _abilities;
    std::vector<std::unique_ptr<Status>> _statuses;
    std::vector<std::unique_ptr<Item>> _items;

public:
    Robot(int max_hp, int attack, int max_mp, int xp_limit, int speed, int vis, bool is_player, int level = 1);

    void act(Robot *robot);
    void deal_damage(Robot *robot, int damage);
    
    int get_hp();
    void set_hp(int v);

    int get_max_hp();
    void set_max_hp(int v);

    int get_attack();
    void set_attack(int v);

    int get_mp();
    void set_mp(int v);

    int get_max_mp();
    void set_max_mp(int v);

    int get_xp();
    void set_xp(int v);

    int get_xp_limit();
    void set_xp_limit(int v);

    int get_level();
    
    int get_speed();
    void set_speed(int v);

    int get_visibility();
    void set_visibility(int v);

    void add_ability(Ability::Type type);
    Ability *get_ability(Ability::Type type);

    void add_status(Status::Type type, int value);
    Status *get_status(Status::Type type);
    void clear_statuses();

    void add_item(Item::Type type);
    bool has_item(int index);
    void use_item(int index);
    const std::vector<std::unique_ptr<Item>>& get_inventory();
    
    bool can_move();
    bool can_use_ability();

    void turn_end();
    
    bool is_player();

    std::vector<Ability::Type> get_abilitys();
    std::vector<Status::Type> get_statuses();
    std::vector<Item::Type> get_items();
};

#endif
