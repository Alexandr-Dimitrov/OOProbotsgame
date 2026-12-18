#ifndef LVLGENERATOR_H
#define LVLGENERATOR_H

#include "lvl_data.h"

class LVLGenerator {

public:
    LVLGenerator() = default;
    virtual LVLData generate(int level) = 0;
    
};

#endif
