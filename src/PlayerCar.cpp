#include "PlayerCar.h"

PlayerCar::PlayerCar(float startX, float startY,
                     float roadLeft, float roadRight)
    : Car(400.0f), m_roadLeft(roadLeft), m_roadRight(roadRight)
{
    m_texture.loadFromFile("assets/graphics/WhiteCar.png");
    m_sprite.setTexture(m_texture);

    // Scale to fit lane
    float targetW = 60.f, targetH = 100.f;
    auto bounds = m_sprite.getLocalBounds();
    m_sprite.setScale(targetW / bounds.width, targetH / bounds.height);
    m_sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    m_sprite.setPosition(startX, startY);
}

void PlayerCar::update(float dt) {
    auto pos = m_sprite.getPosition();
    auto bounds = m_sprite.getGlobalBounds();

    if (m_movingLeft && bounds.left > m_roadLeft)
        m_sprite.move(-m_speed * dt, 0);

    if (m_movingRight && bounds.left + bounds.width < m_roadRight)
        m_sprite.move(m_speed * dt, 0);
}