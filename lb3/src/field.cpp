#include "field.h"

#include <algorithm>

Field::Field(int width, int height, std::vector<CellData> &cells)
{
    _width = std::clamp(width, 10, 20);
    _height = std::clamp(height, 10, 20);
    _grid.resize(_width);
    for (int x = 0; x < _width; x++) {
	for (int y = 0; y < _height; y++) {
	    int i = y * _width + x;
	    _grid[x].push_back(Cell(x, y, cells[i].impassable, cells[i].pass_level));
	    _grid[x].back().set_statuses(cells[i].statuses);
	}
    }
}

int Field::get_width() { return _width; }
int Field::get_height() { return _height; }

Cell* Field::get_cell(int x, int y) {
    if (x >= 0 && y >= 0 && x < _width && y < _height)
	return &_grid[x][y];
    return nullptr;
}

std::vector<Cell*> Field::get_passable_cells() {
    std::vector<Cell*> passable;
    for (int x = 0; x < _width; x++) {
	for (int y = 0; y < _height; y++) {
	    if (not _grid[x][y].get_impass())
		passable.push_back(&_grid[x][y]);
	}
    }
    return passable;
}

Cell* Field::cell_from_robot(Robot *robot) {
    for (auto [key, value] : _robots) {
	if (value == robot)
	    return key;
    }
    return nullptr;
}

Robot* Field::robot_from_cell(Cell *cell) {
    if (_robots[cell])
	return _robots[cell];
    return nullptr;
}

Factory* Field::factory_from_cell(Cell *cell) {
    if (_factorys[cell])
	return _factorys[cell];
    return nullptr;
}

void Field::place_robot(Robot *robot, Cell *cell) {
    Cell *old = cell_from_robot(robot);
    if (old) {
        _robots[old] = nullptr;
        old->set_busy(false);
    }
    _robots[cell] = robot;
    cell->set_busy(true);
}

void Field::move_robot(Robot *robot, Cell *cell) {
    place_robot(robot, cell);

    const std::vector<Status::Type> &statuses = cell->get_statuses();
    for (auto s : statuses) {
	robot->add_status(s, 5);
    }
    cell->pop_status();
}

void Field::remove_robot(Robot *robot) {
    Cell *old = cell_from_robot(robot);
    if (old) {
	_robots[old] = nullptr;
	old->set_busy(false);
    }
}

void Field::place_factory(Factory *factory, Cell *cell) {
    std::pair<int, int> delta[4] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    for (int i = 0; i < 4; i++) {
	Cell *dcell = get_cell(cell->x() + delta[i].first, cell->y() + delta[i].second);
	_factorys[dcell] = factory;
	dcell->set_busy(true);
    }
}
