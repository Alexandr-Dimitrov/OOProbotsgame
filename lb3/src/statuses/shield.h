#ifndef SHIELD_H
#define SHIELD_H

#include "status.h"

class Shield : public Status {
    
private:
    int _shield_hp = 0;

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
