#ifndef LVLGENERATOR_RANDOM_H
#define LVLGENERATOR_RANDOM_H

#include "lvlgenerator.h"

#include <random>

class LVLGeneratorRandom : public LVLGenerator{

private:
    std::mt19937 _rnd{std::random_device{}()};
    Status::Type get_random_status();
    std::vector<CellData> generate_cells(int width, int height, int level);
    bool factory_check_spawn(CellData cell, std::vector<CellData>& free_cells);
    std::vector<EnemyData> spawn_enemies(std::vector<CellData>& free_cells, int count, int level);
    std::vector<FactoryData> spawn_factorys(std::vector<CellData>& free_cells, int count);
    
public:
    virtual LVLData generate(int level);
    
};

#endif
