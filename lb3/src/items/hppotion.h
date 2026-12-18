#ifndef HPPOTION_H
#define HPPOTION_H

#include "item.h"

#include <string>

class HPPotion : public Item {
    
private:

public:
    virtual std::string get_name();
    virtual void use(Robot *caster);
    virtual Type get_type();
};

#endif

