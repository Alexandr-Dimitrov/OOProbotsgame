#include "save_mapper.h"

#include <set>

SaveAbility SaveMapper::save_ability(Ability *ability) {
    return { ability->get_type() , ability->get_level() };
}

SaveStatus SaveMapper::save_status(Status *status) {
    return { status->get_type() , status->get_save_value() };
}

SaveCell SaveMapper::save_cell(Cell *cell) {
    SaveCell data;
    data.x = cell->x();
    data.y = cell->y();
    data.pass_lvl = cell->get_pass_level();
    data.impass = cell->get_impass();
    data.statuses = cell->get_statuses();
    return data;
}

SaveRobot SaveMapper::save_robot(Robot *robot, Cell *cell) {
    SaveRobot data;
    data.cell = save_cell(cell);
    data.hp = robot->get_hp();
    data.maxhp = robot->get_max_hp();
    data.attack = robot->get_attack();
    data.mp = robot->get_mp();
    data.maxmp = robot->get_max_mp();
    data.xp = robot->get_xp();
    data.xplimit = robot->get_xp_limit();
    data.lvl = robot->get_level();
    data.speed = robot->get_speed();
    data.visibility = robot->get_visibility();
    data.isplayer = robot->is_player();
    for (auto type : robot->get_abilitys())
        data.abilities.push_back(save_ability(robot->get_ability(type)));
    for (auto type : robot->get_statuses())
        data.statuses.push_back(save_status(robot->get_status(type)));
    data.items = robot->get_items();
    return data;
}

SaveFactory SaveMapper::save_factory(Factory *factory) {
    SaveFactory data;
    data.top_left = save_cell(factory->get_cell());
    data.cycle = factory->get_cycle();
    data.counter = factory->get_counter();
    return data;
}

SaveField SaveMapper::save_field(Field *field) {
    SaveField data;
    data.width = field->get_width();
    data.height = field->get_height();
    data.grid.resize(data.height, std::vector<SaveCell>(data.width));
    for (int y = 0; y < data.height; y++) {
        for (int x = 0; x < data.width; x++)
            data.grid[y][x] = save_cell(field->get_cell(x, y));
    }
    return data;
}

std::unique_ptr<Robot> SaveMapper::load_robot(SaveRobot &data)
{
    if (data.maxhp <= 0 || data.hp < 0|| data.hp > data.maxhp || data.xp < 0 || data.xp >= data.xplimit ||data.lvl < 1 || data.maxmp < 0 || data.mp < 0 || data.mp > data.maxmp)
        return nullptr;

    auto robot = std::make_unique<Robot>(data.maxhp, data.attack, data.maxmp, data.xplimit, data.speed, data.visibility, data.isplayer, data.lvl);
    robot->set_hp(data.hp);
    robot->set_mp(data.mp);
    robot->set_xp(data.xp);
    for (auto &ability : data.abilities) {
        if (ability.type < Ability::PUNCH_AROUND || ability.type >= Ability::NO_ABILITY)
            return nullptr;
        robot->add_ability(ability.type);
        robot->get_ability(ability.type)->set_level(ability.level);
    }
    std::set<Status::Type> used_statuses;
    for (auto &status : data.statuses) {
        Status *effect = robot->get_status(status.type);
	if (not effect || status.value < 0 || used_statuses.count(status.type))
	    return nullptr;
	used_statuses.insert(status.type);
        effect->set_save_value(status.value);
    }
    for (auto type : data.items) {
        if (type < Item::HP_POTION || type >= Item::NO_ITEM)
            return nullptr;
        robot->add_item(type);
    }
    return robot;
}

std::unique_ptr<Factory> SaveMapper::load_factory(SaveFactory &data, Field *field) {
    int x = data.top_left.x, y = data.top_left.y;
    if (x < 0  || y < 0 || x >= field->get_width() - 1 || y >= field->get_height() - 1)
        return nullptr;
    for (int dx = 0; dx < 2; dx++) {
        for (int dy = 0; dy < 2; dy++) {
            Cell *cell = field->get_cell(x + dx, y + dy);
            if (cell->get_impass() || cell->get_busy())
                return nullptr;
        }
    }
    auto factory = std::make_unique<Factory>(field->get_cell(x, y), data.cycle);
    factory->set_counter(data.counter);
    return factory;
}

std::unique_ptr<Field> SaveMapper::load_field(SaveField &data) {
    if (data.width < 10 || data.width > 20 || data.height < 10 || data.height > 20)
        return nullptr;
    
    std::vector<CellData> cells;
    cells.resize(data.width * data.height);
    for (int y = 0; y < data.height; y++) {
	for (int x = 0; x < data.width; x++) {
            SaveCell &saved_cell = data.grid[y][x];
            if (saved_cell.x != x || saved_cell.y != y || saved_cell.pass_lvl < 1)
                return nullptr;
            int i = y * data.width + x;
            cells[i].x =x;
            cells[i].y =y;
            cells[i].impassable = saved_cell.impass;
            cells[i].pass_level = saved_cell.pass_lvl;
            cells[i].statuses = saved_cell.statuses;
        }
    }
    return std::make_unique<Field>(data.width, data.height, cells);
}
