#ifndef LOOT_H
#define LOOT_H

#include "status.h"

#include <random>

class Loot : public Status {
private:
    std::mt19937 _rnd{std::random_device{}()};
    
public:
    virtual void update(Robot *r, int value);
    virtual Type get_type();
    virtual bool can_move();
    virtual bool can_use_ability();
    virtual void turn_end(Robot *r);
    virtual int change_damage(int damage);
    virtual void reset();
    virtual int get_save_value();
    virtual void set_save_value(int value);
};

#endif
