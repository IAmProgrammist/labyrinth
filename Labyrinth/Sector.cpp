#include "Sector.h"
#include <vector>
#include "Wall.h"
#include <fstream>
#include <string>
#include "json.hpp"
#include "Sector.h"

using namespace nlohmann;

Sector::Sector(std::vector<Wall> walls) {
	_walls = walls;
}

/*
* Will be useful in level
std::ifstream toRead(filename);
	if (toRead.is_open()) {
		json j;
		toRead >> j;
		json sectorArray = j["structs"];
		for (int i = 0; i < sectorArray.size(); i++) {
			json sectorObj = sectorArray[i];
			Sector str(sectorObj);
		}
	}else {
		return false;
	}
*/

bool Sector::parse(json *sector) {
	json* wal = new json;
	*wal = (*sector)["walls"];
	std::vector<Wall> walSet;
	for (int i = 0; i < (*wal).size(); i++) {

	}
}