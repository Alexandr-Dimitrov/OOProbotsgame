#include "lvlgenerator_random.h"
#include <algorithm>

Status::Type LVLGeneratorRandom::get_random_status() {
    std::vector<Status::Type> statuses = { Status::SLOW, Status::OVERLOADING, Status::BURNING, Status::SHIELD, Status::LOOT };
    std::shuffle(statuses.begin(), statuses.end(), _rnd);
    return statuses[0];
}

std::vector<CellData> LVLGeneratorRandom::generate_cells(int width, int height, int level) {
    std::vector<CellData> cells;
    cells.resize(width * height);
    std::uniform_int_distribution<int> celltyperoll(1, 100);
    std::uniform_int_distribution<int> cellstatusroll(1, 100);
    for (int y = 0; y < height; y++) {
	for (int x = 0; x < width; x++) {
	    int i = y * width + x;
	    cells[i].x = x;
	    cells[i].y = y;
	    
	    int typerolled = celltyperoll(_rnd);
	    if (typerolled <= 7) cells[i].impassable = true;
	    else if (typerolled <= 20) cells[i].pass_level = 2;
	    else if (typerolled <= 25) cells[i].pass_level = 3;
	    int statusrolled = cellstatusroll(_rnd);
	    if (statusrolled <= 5) {
		cells[i].statuses.push_back(get_random_status());
		cells[i].statuses.push_back(get_random_status());
	    } else if (statusrolled <= 20) {
		cells[i].statuses.push_back(get_random_status());
	    }
	}
    }
    return cells;
}

bool LVLGeneratorRandom::factory_check_spawn(CellData cell, std::vector<CellData>& free_cells) {
    std::pair<int, int> delta[4] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    for (int i = 0; i < 4; i++) {
        bool is_free = false;
        for (int j = 0; j < free_cells.size(); j++) {
            if (free_cells[j].x == cell.x + delta[i].first &&
                free_cells[j].y == cell.y + delta[i].second) {
                is_free = true;
                break;
            }
        }
        if (not is_free)
            return false;
    }
    return true;
}

std::vector<EnemyData> LVLGeneratorRandom::spawn_enemies(std::vector<CellData>& free_cells, int count, int level) {
    std::vector<EnemyData> enemies;
    for (int i = 0; i < count && not free_cells.empty(); i++) {
        CellData cell = free_cells.back();
        free_cells.pop_back();

        EnemyData enemy = {cell.x, cell.y};
	enemy.hp = 5 + level;
	enemy.mp = 6 + level;
	enemy.attack = 1 + (level / 2);
        enemies.push_back(enemy);
    }
    return enemies;
}

std::vector<FactoryData> LVLGeneratorRandom::spawn_factorys(std::vector<CellData>& free_cells, int count) {
    std::vector<FactoryData> factories;
    std::pair<int, int> delta[4] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    int spawned_factorys = 0;

    for (int i = 0; spawned_factorys < count && not free_cells.empty();) {
        CellData cell = free_cells.back();
        if (not factory_check_spawn(cell, free_cells)) {
            free_cells.pop_back();
            continue;
        }

	spawned_factorys++;
        FactoryData factory = {cell.x, cell.y};
        factories.push_back(factory);

        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < free_cells.size(); k++) {
                if (free_cells[k].x == cell.x + delta[j].first &&
                    free_cells[k].y == cell.y + delta[j].second) {
                    free_cells.erase(free_cells.begin() + k);
                    break;
                }
            }
        }
    }
    return factories;
}

LVLData LVLGeneratorRandom::generate(int level) {
    std::uniform_int_distribution<int> sizeroll(10, 20);
    int height = sizeroll(_rnd), width = sizeroll(_rnd);
    std::vector<CellData> cells = generate_cells(width, height, level);
    
    std::vector<CellData> free_cells;
    for (int i = 0; i < cells.size(); i++) {
	if (!cells[i].impassable) {
	    free_cells.push_back(cells[i]);
	}
    }

    int free_cells_size = free_cells.size();
    std::uniform_int_distribution<int> enemyroll(5, std::min(5 + level, free_cells_size / 3));
    int enemy_size = enemyroll(_rnd);
    std::uniform_int_distribution<int> factoryroll(1, 3);
    int factory_size = factoryroll(_rnd);
    
    std::shuffle(free_cells.begin(), free_cells.end(), _rnd);
    std::vector<EnemyData> enemies = spawn_enemies(free_cells, enemy_size, level);
    std::vector<FactoryData> factorys = spawn_factorys(free_cells, factory_size);

    LVLData lvldata = { width, height, std::make_pair(free_cells[0].x, free_cells[0].y), cells, enemies, factorys };
    return lvldata;
}

