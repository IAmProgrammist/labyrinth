#ifndef WALL
#define WALL
#include "Vec2.h"
#include <SFML/Graphics.hpp>
#include <math.h>

class Wall {
public:
    Vec2 firstPoint;
    Vec2 secondPoint;
    bool isGlass;
    int colorR;
    int colorG;
    int colorB;
    float transparency;
    float emmision;
    bool trigger = false;
    int triggertype = 0;
    bool triggered = false;

    //Cosntructors
    Wall(Vec2 first, Vec2 second);
    Wall(Vec2 first, Vec2 second, bool isGl);
    Wall(Vec2 first, Vec2 second, bool isGl, float transp);
    Wall(Vec2 first, Vec2 second, bool isGl, int R, int G, int B, float transp);
    Wall(Vec2 first, Vec2 second, bool isGl, int R, int G, int B, float transp, float emm);
    Wall();
    void setColor(int R, int G, int B);
    void setTransp(float transp);
    void setEmmision(float emm);
    sf::Color getColorByDist(float dist);
    Wall& operator =(const Wall& v);
private:
    const float WALL_VISIBILITY = 8.0f;
};

#endif // !WALL

