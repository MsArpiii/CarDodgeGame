#pragma once
#include "Car.h"

class PlayerCar : public Car {
private:
    float m_roadLeft;
    float m_roadRight;
    bool m_movingLeft = false;
    bool m_movingRight = false;

public:
    PlayerCar(float startX, float startY,
              float roadLeft, float roadRight);

    void moveLeft()  { m_movingLeft = true; }
    void moveRight() { m_movingRight = true; }
    void stopLeft()  { m_movingLeft = false; }
    void stopRight() { m_movingRight = false; }

    void update(float dt) override;
};