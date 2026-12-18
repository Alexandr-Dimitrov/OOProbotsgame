#ifndef STATUS_H
#define STATUS_H

class Robot;

class Status {
    
public:

    enum Type {
	SLOW,
	OVERLOADING,
	BURNING,
	SHIELD,
	ATTACK_UP,
	LOOT,
	NO_STATUS
    };

    virtual ~Status() = default;
    virtual void update(Robot *r, int value) = 0;
    virtual Type get_type() = 0;
    virtual bool can_move() = 0;
    virtual bool can_use_ability() = 0;
    virtual void turn_end(Robot *r) = 0;
    virtual int change_damage(int damage) = 0;
    virtual void reset() = 0;
    virtual int get_save_value() = 0;
    virtual void set_save_value(int value) = 0;
};

#endif
