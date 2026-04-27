#include "Wall.h"

Wall::Wall(Vec2 first, Vec2 second) {
    firstPoint = first;
    secondPoint = second;
    colorR = 255;
    colorG = 255;
    colorB = 255;
    transparency = 1.0f;
    emmision = 0.0f;
    isGlass = false;
};

Wall::Wall(Vec2 first, Vec2 second, bool isGl) {
    firstPoint = first;
    secondPoint = second;
    colorR = 255;
    colorG = 255;
    colorB = 255;
    transparency = 1.0f;
    emmision = 0.0f;
    isGlass = isGl;
};

Wall::Wall(Vec2 first, Vec2 second, bool isGl, float transp) {
    firstPoint = first;
    secondPoint = second;
    colorR = 255;
    colorG = 255;
    colorB = 255;
    transparency = transp;
    emmision = 0.0f;
    isGlass = isGl;
};
Wall::Wall(Vec2 first, Vec2 second, bool isGl, int R, int G, int B, float transp) {
    firstPoint = first;
    secondPoint = second;
    colorR = R;
    colorG = G;
    colorB = B;
    transparency = transp;
    emmision = 0.0f;
    isGlass = isGl;
};
Wall::Wall(Vec2 first, Vec2 second, bool isGl, int R, int G, int B, float transp, float emm) {
    firstPoint = first;
    secondPoint = second;
    colorR = R;
    colorG = G;
    colorB = B;
    transparency = transp;
    emmision = emm;
    isGlass = isGl;
};
Wall::Wall() {
    firstPoint = Vec2();
    secondPoint = Vec2();
    colorR = 255;
    colorG = 255;
    colorB = 255;
    transparency = 1.0f;
    emmision = 0.0f;
    isGlass = false;
};
void Wall::setColor(int R, int G, int B) {
    colorR = std::max(std::min(R, 255), 0);
    colorG = std::max(std::min(G, 255), 0);
    colorB = std::max(std::min(B, 255), 0);
}
void Wall::setTransp(float transp) {
    transparency = transp;
}
void Wall::setEmmision(float emm) {
    emmision = emm;
}
sf::Color Wall::getColorByDist(float dist) {
    int red = std::min((int)(std::max((-colorR / WALL_VISIBILITY * dist + colorR + emmision * 255.0f), 0.0f)), colorR);
    int green = std::min((int)(std::max((-colorG / WALL_VISIBILITY * dist + colorG + emmision * 255.0f), 0.0f)), colorG);
    int blue = std::min((int)(std::max((-colorB / WALL_VISIBILITY * dist + colorB + emmision * 255.0f), 0.0f)), colorB);
    if (isGlass) {
        sf::Color newCol(red, green, blue, std::max(std::min((int)(transparency * 255), 255), 0));
        return newCol;
    }
    else {
        float k = std::max(std::min(transparency, 1.0f), 0.0f);
        return sf::Color((int)(red * k), (int)(green * k), (int)(blue * k));
    }
}

Wall& Wall::operator =(const Wall& v) {
    if (this == &v) {
        return *this;
    }
    firstPoint = v.firstPoint;
    secondPoint = v.secondPoint;
    isGlass = v.isGlass;
    colorG = v.colorG;
    colorB = v.colorB;
    colorR = v.colorR;
    transparency = v.transparency;
    emmision = v.emmision;

    return *this;
}
