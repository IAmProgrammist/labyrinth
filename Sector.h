#ifndef SECTOR
#define SECTOR

class Sector {
public:
	std::vector<Wall> _walls;
	Sector(std::vector<Wall> walls);
	//Constructor for parsing 
	bool parse(json *sector);
};

#endif // !SECTOR

