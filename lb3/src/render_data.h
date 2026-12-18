#ifndef RENDER_DATA_H
#define RENDER_DATA_H

#include <vector>
#include <string>

struct RenderData {

    struct CellVis {
	bool is_player = false;
	bool is_robot = false;
	bool is_factory = false;
	bool is_unpass = false;
	bool has_status = false;
    };
    std::vector<std::vector<CellVis>> grid;

    std::pair<int, int> player_pos;
    
    int hp, maxhp;
    int attack;
    int mp, maxmp;
    int xp, xplimit;
    int speed, cur_speed;
    int vis;

    std::vector<std::string> items_names;
    
};

#endif
