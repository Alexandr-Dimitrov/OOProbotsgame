#ifndef LVL_DATA_H
#define LVL_DATA_H

#include <vector>
#include <utility>
#include "../statuses/status.h"

struct CellData {
    int x, y;
    bool impassable = false;
    int pass_level = 1;
    std::vector<Status::Type> statuses;
};

struct EnemyData {
    int x, y;
    int hp;
    int attack;
    int mp;
};

struct FactoryData {
    int x, y;
};

struct LVLData {
    int width;
    int height;

    std::pair<int, int> player_pos;
    std::vector<CellData> cells;
    std::vector<EnemyData> enemies;
    std::vector<FactoryData> factories;

    bool fail = false;
};

#endif
