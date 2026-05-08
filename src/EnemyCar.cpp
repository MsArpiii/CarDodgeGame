#include "EnemyCar.h"

EnemyCar::EnemyCar(float startX, float startY,
                   float speed, const std::string& texturePath,
                   float windowHeight)
    : Car(speed), m_windowHeight(windowHeight)
{
    m_texture.loadFromFile(texturePath);
    m_sprite.setTexture(m_texture);

    float targetW = 60.f, targetH = 100.f;
    auto bounds = m_sprite.getLocalBounds();
    m_sprite.setScale(targetW / bounds.width, targetH / bounds.height);
    m_sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    m_sprite.setPosition(startX, startY);

    // Rotate 180 degrees so it faces downward
    m_sprite.setRotation(180.f);
}

void EnemyCar::update(float dt) {
    m_sprite.move(0, m_speed * dt);
}

bool EnemyCar::isOffScreen() const {
    return m_sprite.getPosition().y > m_windowHeight + 100;
}