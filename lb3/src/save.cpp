#include "save.h"

#include <utility>

bool Save::read_tag(std::fstream &file, std::string name) {
    std::string tag;
    return (file >> tag) && tag == name;
}

bool Save::read_count(std::fstream &file, std::string name, int &count, int limit) {
    return read_tag(file, name) && (file >> count) && count >= 0 && count <= limit;
}

void Save::write_robot(std::fstream &file, SaveRobot &robot) {
    file << "ROBOT" << std::endl;
    file << "POSITION " << robot.cell.x << " " << robot.cell.y << std::endl;
    file << "STATS " << robot.hp << " " << robot.maxhp << " " << robot.attack << " " << robot.mp << " " << robot.maxmp << " " << robot.xp << " " << robot.xplimit << " " << robot.lvl << " "  << robot.speed << " " << robot.visibility << " " << robot.isplayer << std::endl;
    file << "ABILITIES " << robot.abilities.size();
    for (auto &ability : robot.abilities)
        file << " " << ability.type << " " << ability.level;
    file << std::endl;
    file << "STATUSES " << robot.statuses.size();
    for (auto &status : robot.statuses)
        file << " " << status.type << " " << status.value;
    file << std::endl;
    file << "ITEMS " <<  robot.items.size();
    for (auto &item : robot.items)
        file << " " << item;
    file << std::endl;
}

bool Save::read_robot(std::fstream &file, SaveRobot &robot) {
    int count;
    if (not read_tag(file, "ROBOT") || not read_tag(file, "POSITION") || not (file >> robot.cell.x >> robot.cell.y) || not read_tag(file, "STATS"))
        return false;
    if (not (file >> robot.hp >> robot.maxhp >> robot.attack >> robot.mp >> robot.maxmp >> robot.xp >> robot.xplimit >> robot.lvl >> robot.speed >> robot.visibility >> robot.isplayer))
        return false;
    if (robot.hp < 0 || robot.hp > robot.maxhp || robot.maxhp < 1 || robot.mp < 0 || robot.mp > robot.maxmp|| robot.attack < 0)
        return false;
    if (not read_count(file, "ABILITIES", count, Ability::NO_ABILITY))
        return false;

    for (int i = 0; i < count; i++) {
	int type;
	int level;
	if (not (file >> type >> level) || type < 0 || type >= Ability::NO_ABILITY || level < 1)
	    return false;
	robot.abilities.push_back({Ability::Type(type), level});
    }
    if (not read_count(file, "STATUSES", count, Status::NO_STATUS))
        return false;
    for (int i = 0; i < count; i++) {
	int type;
	int value;
	if (not (file >> type >> value) || type <0 || type >= Status::NO_STATUS || value < 0)
	    return false;
	robot.statuses.push_back({Status::Type(type), value});
    }
    if (not read_count(file, "ITEMS", count, 400))
        return false;
    for (int i = 0; i < count; i++) {
	int type;
        if (not (file >> type) || type < 0 || type >= Item::NO_ITEM)
            return false;
	robot.items.push_back(Item::Type(type));
    }
    return true;
}

bool Save::read_data(std::fstream &file, SaveData &data) {
    int mode;
    int width;
    int height;
    int count;
    int type;
    if (not read_tag(file, "SAVE")|| not read_tag(file, "SESSION"))
        return false;
    if (not (file >> mode >> data.current_level >> data.levels_count >> data.current_speed >> data.player_lvl))
        return false;
    data.mode = GameMode(mode);
    if (not read_tag(file, "FIELD") || not (file >> width >> height) || width < 10 || width > 20 || height < 10 || height > 20)
        return false;
    data.field.width = width;
    data.field.height = height;
    data.field.grid.resize(height, std::vector<SaveCell>(width));
    if (not read_tag(file, "CELLS"))
        return false;
    for (auto &row : data.field.grid) {
        for (auto &cell : row) {
            if (not read_tag(file, "CELL") || not (file >> cell.x >> cell.y >> cell.pass_lvl >> cell.impass)  || not read_count(file, "CELL_STATUSES", count, Status::NO_STATUS))
                return false;
	    for (int i = 0; i < count; i++) {
		if (not (file >> type))
		    return false;
		cell.statuses.push_back(Status::Type(type));
	    }
        }
    }
    if (not read_count(file, "ROBOTS", count, 400))
        return false;
    data.robots.resize(count);
    for (auto &robot : data.robots) {
        if (not read_robot(file, robot))
            return false;
    }
    if (not read_count(file, "FACTORIES", count, 400))
        return false;
    data.factorys.resize(count);
    for (auto &factory : data.factorys) {
        if (not read_tag(file, "FACTORY") || not (file >>  factory.top_left.x >> factory.top_left.y >> factory.cycle >> factory.counter))
            return false;
    }
    return read_tag(file, "END");
}

bool Save::load(SaveData &data, std::string filename) {
    std::fstream file(filename);
    SaveData temp;
    if (not file || not read_data(file, temp))
        return false;
    data = std::move(temp);
    return true;
}

bool Save::save(SaveData &data, std::string filename) {
    std::fstream file(filename);
    if (not file)
        return false;
    file << "SAVE" << std::endl;
    file << "SESSION " << int(data.mode) << " " << data.current_level << " " << data.levels_count << " " << data.current_speed << " " << data.player_lvl << std::endl;
    file << "FIELD " << data.field.width  << " " << data.field.height << std::endl;
    file << "CELLS" << std::endl;
    for (auto &row : data.field.grid) {
        for (auto &cell : row) {
            file << "CELL " << cell.x << " " << cell.y << " " << cell.pass_lvl << " " << cell.impass << std::endl;
            file << "CELL_STATUSES " << cell.statuses.size();
            for (auto status : cell.statuses)
                file << " " << status;
            file << std::endl;
        }
    }
    file << "ROBOTS " << data.robots.size() << std::endl;
    for (auto &robot : data.robots)
        write_robot(file, robot);
    file << "FACTORIES "  << data.factorys.size() << std::endl;
    for (auto &factory : data.factorys)
        file << "FACTORY " << factory.top_left.x << " " << factory.top_left.y << " " << factory.cycle << " " << factory.counter << std::endl;
    file << "END" << std::endl;
    file.close();
    return file.good();
}
