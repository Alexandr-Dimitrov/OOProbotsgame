#ifndef BURNING_H
#define BURNING_H

#include "status.h"

class Burning : public Status {
    
private:
    int _damage = 1;
    int _turns_left = 0;
    int _turns_amout;
    
public:
    Burning(int turns);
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
