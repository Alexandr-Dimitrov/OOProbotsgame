#include "visualise.h"

#include <iostream>
#include <cmath>

Visualise::Visualise()
{}

void Visualise::reset_lvl() {
    _seen_impass.clear();
}

std::string Visualise::choose_symbol(RenderData::CellVis &cv) {
    std::string symbol = "□";
    bool highlight = false;

    if (cv.is_unpass) {
        symbol = "■";
        highlight = (_vismode == UNPASS);
    } else if (cv.is_factory) {
        symbol = "f";
        highlight = (_vismode == ENEMYS); 
    } else if (cv.is_robot) {
        if (cv.is_player) {
            symbol = "R";
        } else {
            symbol = "r";
            highlight = (_vismode == ENEMYS);
        }
    } 
    else if (cv.has_status) {
        highlight = (_vismode == STATUSES);
    }

    if (highlight)
        return "\033[31m" + symbol + "\033[0m";
    return symbol;
}

void Visualise::change_mode() {
    if (_vismode == DEFAULT) _vismode = ENEMYS;
    else if (_vismode == ENEMYS) _vismode = UNPASS;
    else if (_vismode == UNPASS) _vismode = STATUSES;
    else _vismode = DEFAULT;
}

void Visualise::print_all(RenderData data) {
    print_player_status(data);
    print_inventory(data);
    print_field(data);
}

void Visualise::print_field(RenderData data) {
    int height = data.grid.size();
    int width = data.grid[0].size();

    std::cout << "   ";
    for (int x = 0; x < width; x++) {
	std::cout << x << " ";
	if (x <= 9)
	    std::cout << " ";
    }
    std::cout << std::endl << std::endl;

    for (int y = 0; y < height; y++) {
	std::cout << y << " ";
	if (y <= 9)
	    std::cout << " ";
	for (int x = 0; x < width; x++) {
	    if (_seen_impass.count({x, y}) != 0) {
		std::cout << choose_symbol(data.grid[y][x]) << "  ";
		continue;
	    }
	    
	    int dx = x - data.player_pos.first, dy = y - data.player_pos.second;
	    if (data.vis < std::sqrt(dx * dx + dy * dy)) {
		std::cout << "#  ";
		continue;
	    }
	    if (data.grid[y][x].is_unpass) _seen_impass.insert({x, y});
	    std::cout << choose_symbol(data.grid[y][x]) << "  ";
	}
	std::cout << std::endl << std::endl;
    }
}

void Visualise::print_player_status(RenderData data) {
    std::cout << "HP ["     << data.hp        << "/" << data.maxhp   << "] "
	      << "MP ["     << data.mp        << "/" << data.maxmp   << "] "
	      << "XP ["     << data.xp        << "/" << data.xplimit << "] "
	      << "Speed ["  << data.cur_speed << "/" << data.speed   << "] "
	      << "Attack [" << data.attack    << "]" << std::endl    << std::endl;
}

void Visualise::print_inventory(RenderData data) {
    std::cout << "Inventory:" << std::endl;
    if (data.items_names.empty()) {
	std::cout << "Empty" << std::endl;
	return;
    }
    for (int i = 0; i < data.items_names.size(); i++) {
	std::cout << i << ": " << data.items_names[i] << std::endl;
    }
}
