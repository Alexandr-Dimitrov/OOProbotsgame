#ifndef RANGE_ATTACK_H
#define RANGE_ATTACK_H

#include "ability.h"

class RangeAttack : public Ability {

private:
    int _lvl = 1;
    
public:
    virtual void use(Robot *caster, Cell *cell, Field *field);
    virtual Type get_type();
    virtual bool can_use(Robot *caster, Cell *cell, Field *field);
    virtual int cost();
    virtual void lvl_up();
    virtual int get_level();
    virtual void set_level(int level);
};

#endif
