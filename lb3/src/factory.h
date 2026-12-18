#ifndef FACTORY_H
#define FACTORY_H

#include "cell.h"

class Factory {

private:
    int _cycle, _counter = 0;
    Cell *_top_left;
    
public:
    Factory(Cell *top_left, int cycle);

    bool tick();

    Cell* get_cell();
    int get_cycle();
    void set_counter(int counter);
    int get_counter();
    
};

#endif
