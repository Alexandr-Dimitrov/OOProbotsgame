#ifndef BUFFATTACK_H
#define BUFFATTACK_H

#include "item.h"

#include <string>

class BuffAttack : public Item {
    
private:

public:
    virtual std::string get_name();
    virtual void use(Robot *caster);
    virtual Type get_type();    
};

#endif


