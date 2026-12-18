#include "cell.h"

#include <algorithm>
#include <cmath>

Cell::Cell(int x, int y, bool impas, int pass_level)
    : _x(x), _y(y), _impassable(impas), _pass_level(pass_level)
{}

int Cell::x() { return _x; }
int Cell::y() { return _y; }

bool Cell::get_busy() { return _busy; }
void Cell::set_busy(bool busy) { _busy = busy; }

bool Cell::get_impass() { return _impassable; }
void Cell::set_impass(bool impass) { _impassable = impass; }

int Cell::get_pass_level() { return _pass_level; }
void Cell::set_pass_level(int level) { _pass_level = std::max(1, level); }

float Cell::dist(Cell *cell) {
    float dx = _x - cell->_x, dy = _y - cell->_y;;
    return std::sqrt(dx * dx + dy * dy);
}

void Cell::set_statuses(std::vector<Status::Type> statuses) {
    _statuses = statuses;
}

const std::vector<Status::Type>& Cell::get_statuses() {
    return _statuses;
}

void Cell::pop_status() {
    if (_statuses.empty())
 	return;
    std::shuffle(_statuses.begin(), _statuses.end(), _rnd);
    _statuses.pop_back();
}

bool Cell::has_status() {
    return _statuses.size() != 0;
}
