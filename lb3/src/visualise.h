#ifndef VISUALISE_H
#define VISUALISE_H

#include <set>
#include "render_data.h"

class Visualise {

private:
    enum VisMode {
	DEFAULT,
	ENEMYS,
	UNPASS,
	STATUSES
    };
    
    std::set<std::pair<int, int>> _seen_impass;
    VisMode _vismode = VisMode::DEFAULT;
    
public:
    Visualise();

    void reset_lvl();
    std::string choose_symbol(RenderData::CellVis &cv);
    void change_mode();
    void print_all(RenderData data);
    void print_field(RenderData data);
    void print_player_status(RenderData data);
    void print_inventory(RenderData data);
};

#endif
