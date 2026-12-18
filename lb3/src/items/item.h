#ifndef ITEM_H
#define ITEM_H

#include <string>

class Robot;

class Item {
    
public:

    enum Type {
	HP_POTION,
	MP_POTION,
	BUFF_ATTACK,
	NO_ITEM
    };
    
    virtual ~Item() = default;
    virtual std::string get_name() = 0;
    virtual void use(Robot *caster) = 0;
    virtual Type get_type() = 0;
    
};

#endif
