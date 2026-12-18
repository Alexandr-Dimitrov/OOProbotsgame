#include "factory.h"

Factory::Factory(Cell *top_left, int cycle)
    : _top_left(top_left), _cycle(cycle)
{}

bool Factory::tick() {
    _counter++;
    if (_counter == _cycle) {
	_counter = 0;
	return true;
    }
    return false;
}

Cell* Factory::get_cell() {
    return _top_left;
}

int Factory::get_cycle() { return _cycle; }
int Factory::get_counter() { return _counter; }
void Factory::set_counter(int counter) { _counter = counter; }
