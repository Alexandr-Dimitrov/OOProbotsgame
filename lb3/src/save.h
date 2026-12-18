#ifndef SAVE_H
#define SAVE_H

#include "save_data.h"

#include <fstream>
#include <string>

class Save {

private:
    bool read_tag(std::fstream &file, std::string name);
    bool read_count(std::fstream &file, std::string name, int &count, int limit);
    
    void write_robot(std::fstream &file, SaveRobot &robot);
    bool read_robot(std::fstream &file, SaveRobot &robot);
    bool read_data(std::fstream &file, SaveData &data);

public:
    
    bool save(SaveData &data, std::string filename);
    bool load(SaveData &data, std::string filename);

};

#endif
