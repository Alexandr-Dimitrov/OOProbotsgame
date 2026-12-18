#ifndef CELL_H
#define CELL_H

#include "./statuses/status.h"

#include <vector>
#include <random>

class Cell {
    
private:
    int _x, _y;
    bool _impassable;
    bool _busy = false;
    int _pass_level;

    std::vector<Status::Type> _statuses;

    std::mt19937 _rnd{std::random_device{}()};
    
public:
    Cell(int x, int y, bool impas, int pass_level);
    
    int x();
    int y();

    bool get_busy();
    void set_busy(bool busy);

    bool get_impass();
    void set_impass(bool impass);

    int get_pass_level();
    void set_pass_level(int level);

    float dist(Cell *cell);

    void set_statuses(std::vector<Status::Type> statuses);
    const std::vector<Status::Type>& get_statuses();
    void pop_status();
    bool has_status();
    
};

#endif
