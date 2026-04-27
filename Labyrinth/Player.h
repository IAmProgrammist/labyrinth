#ifndef PLAYER
#define PLAYER

class Player {
public:
    float playerPosX/* = 4.0f*/;
    float playerPosY/* = 7.0f*/;
    const float SPEED_PER_MILLISECOND = 500.0f;
    Player();
    Player(float posX, float posY);
    int move(Vec2 movement, Level l);
    bool doesIntersect(Wall v);
}

#endif // !PLAYER