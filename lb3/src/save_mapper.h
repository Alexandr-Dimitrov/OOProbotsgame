#ifndef SAVE_MAPPER_H
#define SAVE_MAPPER_H

#include "save_data.h"
#include "field.h"
#include "robot.h"
#include "factory.h"
#include <memory>
#include <vector>

class SaveMapper {
    
private:
    SaveAbility save_ability(Ability *ability);
    SaveStatus save_status(Status *status);
    SaveCell save_cell(Cell *cell);
    
public:
    SaveRobot save_robot(Robot *robot, Cell *cell);
    SaveFactory save_factory(Factory *factory);
    SaveField save_field(Field *field);
    std::unique_ptr<Robot> load_robot(SaveRobot &data);
    std::unique_ptr<Factory> load_factory(SaveFactory &data, Field *field);
    std::unique_ptr<Field> load_field(SaveField &data);
    
};

#endif
