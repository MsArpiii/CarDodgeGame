#pragma once
#include "Car.h"
#include <string>

class EnemyCar : public Car {
private:
    float m_windowHeight;

public:
    EnemyCar(float startX, float startY,
             float speed, const std::string& texturePath,
             float windowHeight);

    void update(float dt) override;
    bool isOffScreen() const;
};