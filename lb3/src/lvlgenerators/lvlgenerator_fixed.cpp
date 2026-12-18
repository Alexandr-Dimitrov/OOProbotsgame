#include "lvlgenerator_fixed.h"

#include <fstream>

bool readlvl(int lvl, std::vector<std::vector<char>>& map) {
    std::ifstream file("levels.txt");
    if (not file.is_open())
        return false;

    map.clear();
    int levels_count;
    if (not (file >> levels_count))
        return false;
    if (lvl < 1 || lvl > levels_count)
        return false;

    std::string line;
    std::getline(file, line);
    int current_level = 0;
    std::vector<std::vector<char>> current_map;
    while (std::getline(file, line)) {
	if (line.empty()) {
	    if (not current_map.empty()) {
		current_level++;
		if (current_level == lvl) {
		    map = current_map;
		    return true;
		}
		current_map.clear();
	    }
	} else {
	    std::vector<char> row;
	    for (char c : line)
		row.push_back(c);
	    current_map.push_back(row);
	}
    }
    if (not current_map.empty()) {
	current_level++;
	if (current_level == lvl) {
	    map = current_map;
	    return true;
	}
    }
    return false;
}

LVLData LVLGeneratorFixed::generate(int level) {
    std::vector<std::vector<char>> map;
    LVLData data;
    if (not readlvl(level, map)) {
	data.fail = true;
	return data;
    }
    int height = map.size(), width = map[0].size();
    data.width = width;
    data.height = height;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            CellData cell;
            cell.x = x;
            cell.y = y;
            switch (map[y][x]) {
            case '.':
                break;
            case '#':
                cell.impassable = true;
                break;
            case 'R':
                data.player_pos = {x, y};
                break;
            case 'r': {
                EnemyData enemy{};
                enemy.x = x;
                enemy.y = y;
                enemy.hp = 6 + level;
                enemy.attack = 2 + (level / 2);
                enemy.mp = 5 + level;
                data.enemies.push_back(enemy);
                break;
            }
	    case 'f': {
		if (map[y][x + 1] == 'f' && map[y + 1][x] == 'f' && map[y + 1][x + 1] == 'f') {
		    FactoryData factory = {x, y};
		    data.factories.push_back(factory);
		}
		break;
	    }
            default:
                data.fail = true;
                return data;
            }
            data.cells.push_back(cell);
        }
    }
    return data;
}
