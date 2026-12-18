#ifndef ABILITY_H
#define ABILITY_H

class Robot;
class Field;
class Cell;

class Ability {

public:

    enum Type {
	PUNCH_AROUND,
	RANGE_ATTACK,
	HEAL,
	TELEPORT,
	NO_ABILITY
    };

    virtual ~Ability() = default;
    virtual void use(Robot *caster, Cell *cell, Field *field) = 0;
    virtual Type get_type() = 0;
    virtual bool can_use(Robot *caster, Cell *cell, Field *field) = 0;
    virtual int cost() = 0;
    virtual void lvl_up() = 0;
    virtual int get_level() = 0;
    virtual void set_level(int level) = 0;
};

#endif
