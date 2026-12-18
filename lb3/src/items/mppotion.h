#ifndef MPPOTION_H
#define MPPOTION_H

#include "item.h"

#include <string>

class MPPotion : public Item {
    
private:

public:
    virtual std::string get_name();
    virtual void use(Robot *caster);
    virtual Type get_type();    
};

#endif


