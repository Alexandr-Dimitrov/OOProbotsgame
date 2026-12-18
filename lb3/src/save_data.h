#ifndef SAVE_DATA_H
#define SAVE_DATA_H

#include "./abilities/ability.h"
#include "./statuses/status.h"
#include "./items/item.h"

#include <vector>

struct SaveAbility {
    Ability::Type type;
    int level = 1;
};

struct SaveStatus {
    Status::Type type;
    int value = 0;
};

struct SaveCell {
    int x, y;
    int pass_lvl = 1;
    bool impass = false;
    std::vector<Status::Type> statuses;
};

struct SaveRobot {
    SaveCell cell;
    int hp, maxhp;
    int attack;
    int mp, maxmp;
    int xp = 0, xplimit;
    int lvl = 1;
    int speed;
    int visibility;
    bool isplayer;
    std::vector<SaveAbility> abilities;
    std::vector<SaveStatus> statuses;
    std::vector<Item::Type> items;
};

struct SaveFactory {
    int cycle, counter = 0;
    SaveCell top_left;
};

struct SaveField {
    int height, width;
    std::vector<std::vector<SaveCell>> grid;
};

enum GameMode {
    FIXED,
    RANDOM,
    INFINITE
};

struct SaveData {
    SaveField field;
    std::vector<SaveRobot> robots;
    std::vector<SaveFactory> factorys;
    GameMode mode = GameMode::RANDOM;
    int current_level = 1;
    int levels_count = 0;
    int current_speed = 0;
    int player_lvl = 1;
};

#endif
