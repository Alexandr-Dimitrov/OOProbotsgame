#ifndef FIELD_H
#define FIELD_H

#include "./lvlgenerators/lvl_data.h"
#include "cell.h"
#include "robot.h"
#include "factory.h"
#include "./statuses/status.h"

#include <vector>
#include <random>
#include <map>

class Field {
    
private:
    int _width, _height;
    std::vector<std::vector<Cell>> _grid;
    std::map<Cell*, Robot*> _robots;
    std::map<Cell*, Factory*> _factorys;
    std::mt19937 _rnd{std::random_device{}()};

public:
    Field(int width, int height, std::vector<CellData> &cells);
    
    int get_width();
    int get_height();

    Cell* get_cell(int x, int y);

    std::vector<Cell*> get_passable_cells();

    Cell* cell_from_robot(Robot *robot);
    Robot* robot_from_cell(Cell *cell);

    Factory* factory_from_cell(Cell *cell);

    void place_robot(Robot *robot, Cell *cell);
    void move_robot(Robot *robot, Cell *cell);
    void remove_robot(Robot *robot);

    void place_factory(Factory *factory, Cell *cell);
};

#endif
