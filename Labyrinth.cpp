#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <math.h>
#include <algorithm>
#include <limits>
#include <ctime>
#include <chrono>
#include "Vec2.h"
#include "Wall.h"
#include "Pair.h"

using namespace std;

const float PI = 3.14159265358979323846;

bool intersect(Wall wall, Vec2 player, Vec2 playerFar)
{
    float x1 = wall.firstPoint.x;
    float y1 = wall.firstPoint.y;
    float x2 = wall.secondPoint.x;
    float y2 = wall.secondPoint.y;
    float x3 = player.x;
    float y3 = player.y;
    float x4 = playerFar.x;
    float y4 = playerFar.y;
    if (x2 != x1 && x3 != x4)
    {
        bool cond1 =
            ((y4 > (((y1 - y2) * x4 + (x1 * y2 - x2 * y1)) / (-(x2 - x1))))
                &&
                (y3 < (((y1 - y2)* x3 + (x1 * y2 - x2 * y1)) / (-(x2 - x1)))))
            ||
            ((y4 < (((y1 - y2)* x4 + (x1 * y2 - x2 * y1)) / (-(x2 - x1))))
                &&
                (y3 > (((y1 - y2) * x3 + (x1 * y2 - x2 * y1)) / (-(x2 - x1)))));
        bool cond2 =
            ((y1 > (((y3 - y4) * x1 + (x3 * y4 - x4 * y3)) / (-(x4 - x3))))
                &&
                (y2 < (((y3 - y4)* x2 + (x3 * y4 - x4 * y3)) / (-(x4 - x3)))))
            ||
            ((y1 < (((y3 - y4)* x1 + (x3 * y4 - x4 * y3)) / (-(x4 - x3))))
                &&
                (y2 > (((y3 - y4) * x2 + (x3 * y4 - x4 * y3)) / (-(x4 - x3)))));
        return cond1 && cond2;
    }
    else if (x2 == x1 && x3 != x4)
    {
        bool cond1 = ((x3 > x2) && (x4 < x2)) || ((x3 < x2) && (x4 > x2));
        bool cond2 =
            ((y1 > (((y3 - y4) * x1 + (x3 * y4 - x4 * y3)) / (-(x4 - x3))))
                &&
                (y2 < (((y3 - y4)* x2 + (x3 * y4 - x4 * y3)) / (-(x4 - x3)))))
            ||
            ((y1 < (((y3 - y4)* x1 + (x3 * y4 - x4 * y3)) / (-(x4 - x3))))
                &&
                (y2 > (((y3 - y4) * x2 + (x3 * y4 - x4 * y3)) / (-(x4 - x3)))));
        return cond1 && cond2;
    }
    else if (x2 != x1 && x3 == x4)
    {
        bool cond1 =
            ((y4 > (((y1 - y2) * x4 + (x1 * y2 - x2 * y1)) / (-(x2 - x1))))
                &&
                (y3 < (((y1 - y2)* x3 + (x1 * y2 - x2 * y1)) / (-(x2 - x1)))))
            ||
            ((y4 < (((y1 - y2)* x4 + (x1 * y2 - x2 * y1)) / (-(x2 - x1))))
                &&
                (y3 > (((y1 - y2) * x3 + (x1 * y2 - x2 * y1)) / (-(x2 - x1)))));
        bool cond2 = ((x1 > x4) && (x2 < x4)) || ((x1 < x4) && (x2 > x4));
        return cond1 && cond2;
    }
    else
    {
        return false;
    }
}


//works sus
float getAngleBetweenVectors(std::pair<float, float> A, std::pair<float, float> B)
{
    return acos((A.first * B.first + A.second * B.second) / ((sqrt(A.first * A.first + A.second * A.second)) * (sqrt(B.first * B.first + B.second * B.second))));
}

Vec2 crossVector(Vec2 wallB, Vec2 wallC, Vec2 player, Vec2 playerFar)
{
    float A1 = (wallB.y - wallC.y);
    float B1 = (wallC.x - wallB.x);
    float C1 = ((wallB.x * wallC.y) - (wallC.x * wallB.y));
    float A2 = (player.y - playerFar.y);
    float B2 = (playerFar.x - player.x);
    float C2 = ((player.x * playerFar.y) - (playerFar.x * player.y));
    float x = 0.0f;
    float y = 0.0f;
    if (B1 != 0)
    {
        x = (B1 * C2 - B2 * C1) / (B2 * A1 - B1 * A2);
        y = -(A1 * x + C1) / B1;
    }
    else if (A1 != 0)
    {
        x = -(C1 / A1);
        y = (A2 * C1 - A1 * C2) / (A1 * B2);
    }
    return Vec2(x, y);
}

int main()
{
    sf::Font font;
    if (!font.loadFromFile("f.TTF")) {
        std::cout << "No font found!" << "\n";
    }
    unsigned __int64 renderTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();;
    int SCREEN_WIDTH = 2 * sf::VideoMode::getDesktopMode().width / 3;//app.getSize().x;
    int SCREEN_HEIGHT = 2 * sf::VideoMode::getDesktopMode().height / 3; //app.getSize().y;
    int mouseX = sf::Mouse::getPosition().x;
    bool paused = false;
    float MAX_DISTANCE = 48.0f;
    const float UPDOWN_STRENGTH = 15;
    float degreeOffset = 180.0f;
    float playerPosX = 4.0f;
    float playerPosY = 7.0f;
    const float SPEED_PER_MILLISECOND = 500.0f;
    const float FOV = 60.0f;
    bool debugDraw = false;
    bool debugCanRotate = true;
    bool debugShowPosAndRot = false;
    bool walkingLastFrame = false;
    bool showFPS = true;
    float upDown = 0.0f;
    const float DOWN_UP_TIME_PER_MILLISECOND = 100.0f;
    bool wasPressedE = false;
    bool wasPressedQ = false;
    float tiltCamX = 0.0f;
    const float maxTiltX = 3.0f;
    const float TILT_SPEED_PER_MILLISECOND = 100.0f;
    const int MAX_GLASS_ITERATIONS = 4;
    float tiltCam = 0.0f;
    float maxDeg = atan((static_cast<float>(SCREEN_HEIGHT) / 6) / (static_cast<float>(SCREEN_WIDTH) / 2)) * 180.0 / PI;

    std::vector<Wall> segments =
    {
        //Wall(Vec2(0.0f, 2.0f), Vec2(0.0f, 6.0f)),
        Wall(Vec2(0.0f, 6.0f), Vec2(2.0f, 8.0f)),
        Wall(Vec2(2.0f, 8.0f), Vec2(6.0f, 8.0f)),
        Wall(Vec2(6.0f, 8.0f), Vec2(8.0f, 6.0f)),
        Wall(Vec2(8.0f, 6.0f), Vec2(8.0f, 2.0f)),
        Wall(Vec2(8.0f, 2.0f), Vec2(6.0f, 0.0f)),
        Wall(Vec2(6.0f, 0.0f), Vec2(2.0f, 0.0f)),
        Wall(Vec2(2.0f, 0.0f), Vec2(0.0f, 2.0f)),

    };
    //Красный зелёный жёлтый фиолетовый
    std::vector<Wall> glassWalls = {
        Wall(Vec2(2.0f, 1.0f), Vec2(2.0f, 2.0f),true,255, 0, 0,  0.2f),
        Wall(Vec2(2.0f, 2.0f), Vec2(3.0f, 1.0f),true, 255, 0, 0, 0.2f),
        Wall(Vec2(3.0f, 1.0f), Vec2(2.0f, 1.0f), true, 255, 0, 0, 0.2f),
        Wall(Vec2(1.0f, 3.0f), Vec2(3.0f, 7.0f), true, 0, 255, 0, 0.2f, 1.0f),
        Wall(Vec2(3.0f, 7.0f), Vec2(3.0f, 4.0f), true, 0, 255, 0, 0.2f, 0.5f),
        Wall(Vec2(3.0f, 4.0f), Vec2(1.0f, 3.0f), true, 0, 255, 0, 0.2f),
        Wall(Vec2(5.0f, 7.0f), Vec2(6.0f, 7.0f), true, 255, 255, 0, 0.2f),
        Wall(Vec2(6.0f, 7.0f), Vec2(6.0f, 6.0f), true, 255, 255, 0, 0.2f),
        Wall(Vec2(6.0f, 6.0f), Vec2(5.0f, 7.0f), true, 255, 255, 0, 0.2f),
        Wall(Vec2(5.0f, 1.0f), Vec2(5.0f, 4.0f), true, 255, 0, 255, 0.2f),
        Wall(Vec2(5.0f, 4.0f), Vec2(7.0f, 5.0f), true, 255, 0, 255, 0.2f),
        Wall(Vec2(7.0f, 5.0f), Vec2(5.0f, 1.0f), true, 255, 0, 255, 0.2f)
    };
    // Create the main window
    sf::RenderWindow app(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "SFML window");
    app.setMouseCursorVisible(false);
    // Start the game loop

    while (app.isOpen())

    {
        app.clear();
        long now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count() - renderTime;
        int fps = 1000.0f / (now);
        float SPEED = now / SPEED_PER_MILLISECOND;
        float tiltSpeed = now / TILT_SPEED_PER_MILLISECOND;
        float upDownSpeed = now / DOWN_UP_TIME_PER_MILLISECOND;
        renderTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        sf::Event event;

        while (app.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                app.close();
            }
            if (event.type == sf::Event::Resized)
            {
                sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
                app.setView(sf::View(visibleArea));
                SCREEN_HEIGHT = event.size.height;
                SCREEN_WIDTH = event.size.width;
                maxDeg = atan((static_cast<float>(SCREEN_HEIGHT) / 6) / (static_cast<float>(SCREEN_WIDTH) / 2)) * 180.0 / PI;
            }
            else if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                {
                    app.close();
                }
                else if (event.key.code == sf::Keyboard::P) {
                    paused = !paused;

                    app.setMouseCursorVisible(paused);
                    if (!paused) {

                        sf::Mouse::setPosition(sf::Vector2<int>(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2), app);
                    }
                }
            }
        }


        float sinOffset = sin(degreeOffset * (PI / 180.0f));
        float cosOffset = cos(degreeOffset * (PI / 180.0f));
        Vec2 start(playerPosX, playerPosY);
        Vec2 endVector(playerPosX, playerPosY);
        if (!paused) {

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            {
                endVector.y += cosOffset * SPEED;
                endVector.x += sinOffset * SPEED;
                walkingLastFrame = true;
            }
            else {
                walkingLastFrame = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            {
                endVector.y += sinOffset * SPEED;
                endVector.x -= cosOffset * SPEED;
                walkingLastFrame = true;
            }
            else if (!walkingLastFrame) {
                walkingLastFrame = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            {
                endVector.y -= cosOffset * SPEED;
                endVector.x -= sinOffset * SPEED;
                walkingLastFrame = true;
            }
            else if (!walkingLastFrame) {
                walkingLastFrame = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            {
                endVector.y -= sinOffset * SPEED;
                endVector.x += cosOffset * SPEED;
                walkingLastFrame = true;
            }
            else if (!walkingLastFrame) {
                walkingLastFrame = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            {
                if (tiltCamX < 0) {
                    tiltCamX += tiltSpeed;
                }
                if (wasPressedE && tiltCamX + tiltSpeed <= maxTiltX) {
                    tiltCamX += tiltSpeed;
                }
                wasPressedE = true;
            }
            else {
                wasPressedE = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            {
                if (tiltCamX > 0) {
                    tiltCamX -= tiltSpeed;
                }
                if (wasPressedQ && tiltCamX - tiltSpeed >= -maxTiltX) {
                    tiltCamX -= tiltSpeed;
                }
                wasPressedQ = true;
            }
            else {
                wasPressedQ = false;
            }
            if ((!wasPressedE && !wasPressedQ) || (wasPressedE && wasPressedQ)) {
                if (tiltCamX > tiltSpeed) {
                    tiltCamX -= tiltSpeed;
                }
                else if (tiltCamX < -tiltSpeed) {
                    tiltCamX += tiltSpeed;
                }
                else {
                    tiltCamX = 0;
                }
            }
            if (walkingLastFrame) {
                upDown += upDownSpeed;
            }
            else {
                upDown = 0.0f;
            }
            playerPosY = endVector.y;
            playerPosX = endVector.x;
        }
        float countedDeg = maxDeg * ((2 * atan(tiltCamX)) / PI);
        if (!paused) {
            int mouseXNow = sf::Mouse::getPosition().x;
            if (debugCanRotate)
            {
                degreeOffset += static_cast<float>(mouseXNow - mouseX) / 5.0f;
            }
            sf::Mouse::setPosition(sf::Vector2<int>(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2), app);
            mouseX = sf::Mouse::getPosition().x;
        }
        if (debugShowPosAndRot)
        {
            std::cout << "x: " << playerPosX << ", y: " << playerPosY << ", degOffset: " << degreeOffset << "\n";
        }
        sf::RenderTexture rendTexture;
        rendTexture.create(SCREEN_WIDTH + SCREEN_WIDTH/3 ,SCREEN_HEIGHT + SCREEN_HEIGHT/3);
        rendTexture.clear();
        int renderWidth = rendTexture.getSize().x;
        float renderHeight = rendTexture.getSize().y;
        float addScreenWidth = (renderWidth / 2) - ((renderWidth / 2) / cos(abs(countedDeg) * PI / 180.0f));
        float degFisheyeCorrection = (180 - FOV) / 2;
        float upDownCorr = sin(upDown);
        for (float iterations = renderWidth + renderWidth / 6; iterations >= -renderWidth / 6; iterations -= 1)
        {
            float deg = (((180 - ((180 - FOV) / 2)) - (180 - ((180 - FOV) / 2) - FOV)) / -renderWidth) * iterations + (180 - ((180 - FOV) / 2)) - degreeOffset;
            degFisheyeCorrection = deg + degreeOffset;
            float degree = deg;
            float tang = tan(deg * (PI / 180.0f));
            float cosin = cos(deg * (PI / 180.0f));
            float cosinFish = cos(degFisheyeCorrection * (PI / 180.0f));
            while (degree >= 360.0f || degree < 0.0f)
            {
                if (degree > 0)
                {
                    degree -= 360;
                }
                else
                {
                    degree += 360;
                }
            }
            float farX = cosin * MAX_DISTANCE + playerPosX;
            float farY = (tang * (farX - playerPosX)) + playerPosY;
            float dist = std::numeric_limits<float>::max();
            Wall foundWall;
            bool hasFound = false;
            Vec2 player(playerPosX, playerPosY);
            Vec2 playerFar(farX, farY);
            for (int i = 0; i < segments.size(); i++)
            {
                Wall wall = segments[i];
                if (intersect(wall, player, playerFar))
                {
                    Vec2 distVector = crossVector(wall.firstPoint, wall.secondPoint, player, playerFar);
                    float distC = sqrt((playerPosX - distVector.x) * (playerPosX - distVector.x) + (playerPosY - distVector.y) * (playerPosY - distVector.y));
                    if (distC < dist)
                    {
                        dist = distC;
                        foundWall = wall;
                        hasFound = true;
                    }

                }
            }
            std::vector<Pair<float, Wall>> glassesSorted = {};
                for (Wall a : glassWalls) {
                    if (intersect(a, player, playerFar)) {
                        Vec2 distVector = crossVector(a.firstPoint, a.secondPoint, player, playerFar);
                        float distC = sqrt((playerPosX - distVector.x) * (playerPosX - distVector.x) + (playerPosY - distVector.y) * (playerPosY - distVector.y));
                        if (hasFound) {
                            if (distC < dist) {
                                glassesSorted.push_back(Pair<float, Wall>(distC, a));
                            }
                        }
                        else {
                            glassesSorted.push_back(Pair<float, Wall>(distC, a));
                        }
                    }
                }
            struct {
                bool operator()(Pair<float, Wall> a, Pair<float, Wall> b) const { return a.key > b.key; }
            } customLess;
            std::sort(glassesSorted.begin(), glassesSorted.end(), customLess);
            std::reverse(glassesSorted.begin(), glassesSorted.end());
            if (glassesSorted.size() > MAX_GLASS_ITERATIONS) {
                glassesSorted.resize(MAX_GLASS_ITERATIONS);
            }
            std::reverse(glassesSorted.begin(), glassesSorted.end());
            if (hasFound) {
                float expected = renderHeight;
                float tangCorr = tan(degFisheyeCorrection * (PI / 180.0f));
                float corrDist = sqrt(1 + ((1.0f) / (tangCorr)) * ((1.0f) / (tangCorr)));
                float fixLineHeight = ((static_cast<float>(renderHeight) / 2) * (1.0f + (1.0f / static_cast<float>(corrDist)))) -
                    ((static_cast<float>(renderHeight) / 2) * (1.0f - (1.0f / static_cast<float>(corrDist))));
                float fix = fixLineHeight / expected;

                dist = dist * fix;

                int lineHeight =
                    ((static_cast<float>(renderHeight) / 2) * (1.0f + (1.0f / static_cast<float>(dist)))) -
                    ((static_cast<float>(renderHeight) / 2) * (1.0f - (1.0f / static_cast<float>(dist))));
                sf::Vertex line[] =
                {
                    sf::Vertex(sf::Vector2f(iterations, (renderHeight - lineHeight) / 2 + upDownCorr * UPDOWN_STRENGTH / dist * static_cast<float>(renderHeight) / 200.0f)),
                    sf::Vertex(sf::Vector2f(iterations, (renderHeight - lineHeight) / 2 + lineHeight + upDownCorr * UPDOWN_STRENGTH / dist * static_cast<float>(renderHeight) / 200.0f))
                };
                line[0].color = foundWall.getColorByDist(dist);
                line[1].color = foundWall.getColorByDist(dist);
                rendTexture.draw(line, 2, sf::Lines);
                for (Pair<float, Wall> p : glassesSorted) {
                    float distt = p.key * fix;
                    int lineHeight =
                        ((static_cast<float>(renderHeight) / 2) * (1.0f + (1.0f / static_cast<float>(distt)))) -
                        ((static_cast<float>(renderHeight) / 2) * (1.0f - (1.0f / static_cast<float>(distt))));
                    sf::Vertex line[] =
                    {
                        sf::Vertex(sf::Vector2f(iterations, (renderHeight - lineHeight) / 2 + upDownCorr * UPDOWN_STRENGTH / dist * static_cast<float>(renderHeight) / 200.0f)),
                        sf::Vertex(sf::Vector2f(iterations, (renderHeight - lineHeight) / 2 + lineHeight + upDownCorr * UPDOWN_STRENGTH / dist * static_cast<float>(renderHeight) / 200.0f))
                    };
                    sf::Color color = p.value.getColorByDist(distt);
                    line[0].color = color;
                    line[1].color = color;
                    rendTexture.draw(line, 2, sf::Lines);
                }
                if (debugDraw)
                {
                    rendTexture.display();
                }
            }
        }
        rendTexture.display();
        const sf::Texture& texture = rendTexture.getTexture();
        //I dont know why. I dont want to know why. I should not know why but this shit doesnt fucking work
        sf::Sprite sprite(texture);
        sprite.setOrigin(texture.getSize().x/2, texture.getSize().y/2);
        sprite.setPosition(SCREEN_WIDTH/2, SCREEN_HEIGHT/2);
        //sprite.setPosition(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
        app.draw(sprite);
        sf::View visible = app.getView();
        visible.setRotation(countedDeg);
        app.setView(visible);
        if (paused) {
            sf::Text text;
            text.setFont(font);
            text.setFillColor(sf::Color::Red);
            text.setCharacterSize(SCREEN_HEIGHT / 4);
            text.setPosition(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f);
            text.setString("Paused");
            text.setOrigin(text.getLocalBounds().width / 2.0f, text.getLocalBounds().height / 2.0f);
            text.setRotation(countedDeg);
            app.draw(text);
        }

        if (showFPS) {
            sf::Text text;
            text.setFont(font);
            text.setFillColor(sf::Color::Red);
            text.setCharacterSize(20);
            text.setPosition(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f);
            text.setString(to_string(fps));
            text.setOrigin(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f);
            text.setRotation(countedDeg);
            app.draw(text);
        }


        app.display();
    }
    return EXIT_SUCCESS;
}