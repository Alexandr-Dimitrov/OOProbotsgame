#include "game.h"
#include "./lvlgenerators/lvlgenerator.h"
#include "./lvlgenerators/lvlgenerator_fixed.h"
#include "./lvlgenerators/lvlgenerator_random.h"

#include <iostream>
#include <fstream>

int main() {
    int width, height;
    int i, levels = 0;
    std::string s;
    
    std::cout << "Choose game mode:" << std::endl
	      << "1. Infinite levels" << std::endl
	      << "2. Random levels" << std::endl
	      << "3. Fixed levels" << std::endl;
    std::getline(std::cin, s);
    i = std::stoi(s);
    
    switch (i) {
    case 1: {
	Game<LVLGeneratorRandom> game(0);
	game.show_main_menu();
	break;
    }
    case 2: {
	std::cout << "Enter level count" << std::endl;
	std::getline(std::cin, s);
	levels = std::stoi(s);
	Game<LVLGeneratorRandom> game(levels);
	game.show_main_menu();
	break;
    }
    case 3: {
	std::cout << "Make sure levels.txt is correct" << std::endl;;
	std::ifstream file("levels.txt");
	if (not (file >> levels)) {
	    std::cout << "Failed to read levels.txt" << std::endl;
	    break;
	}
	Game<LVLGeneratorFixed> game(levels);
	game.show_main_menu();
	break;
    }
    default:
	std::cout << "Wrong input" << std::endl;;
    }
    
    return 0;
}
