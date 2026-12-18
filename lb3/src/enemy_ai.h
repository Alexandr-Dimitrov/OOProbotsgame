#ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include "field.h"

#include <vector>
#include <random>

class EnemyAI {
    
private:
    std::mt19937 _rnd{std::random_device{}()};
    Field *_field;

    std::vector<Cell*> scan_visible(Cell *pos, int visibility);
    std::vector<Robot*> find_robots(std::vector<Cell*> &cells);
    Robot* find_player(std::vector<Robot*> &robots);

    void try_to_heal(Robot *enemy);
    void try_to_teleport(std::vector<Cell*> &scanned, Robot *enemy, Robot *player);
    void move_to_player(Robot *enemy, Robot *player, int &speed);
    bool heal_act_robot(Robot* enemy, std::vector<Robot*> &robots);
    void move_random(Robot* enemy, int &speed);
    
    
public:
    EnemyAI(Field *field);
    void enemy_turn(Robot *enemy);

};

#endif
