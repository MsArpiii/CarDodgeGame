#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;

class Car {
protected:
    Sprite m_sprite;
    Texture m_texture;
    float m_speed;

public:
    Car(float speed) : m_speed(speed) {}
    virtual ~Car() {}

    virtual void update(float dt) = 0;

    FloatRect getPosition() const {
        return m_sprite.getGlobalBounds();
    }

    Sprite& getShape() {
        return m_sprite;
    }

    void setPosition(float x, float y) {
        m_sprite.setPosition(x, y);
    }

    Vector2f getPos() const {
        return m_sprite.getPosition();
    }

    float getSpeed() const { return m_speed; }
    void setSpeed(float s) { m_speed = s; }
};