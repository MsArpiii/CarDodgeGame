#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <iomanip>

Game::Game()
    : m_window(VideoMode(600, 800), "Car Dodge Game", Style::Default)
{
    m_window.setFramerateLimit(60);
    srand(static_cast<unsigned>(time(0)));

    // Keep aspect ratio with letterboxing
    m_gameView = View(FloatRect(0, 0, 600, 800));

    // Font
    m_font.loadFromFile("assets/font/game.ttf");

    // Enemy texture list
    m_enemyTextures = {
        "assets/graphics/RedCar1.png",
        "assets/graphics/RedCar2.png",
        "assets/graphics/YellowCar1.png",
        "assets/graphics/YellowCar2.png",
        "assets/graphics/YellowCar3.png"
    };

    // Road
    m_road.setSize(Vector2f(m_roadRight - m_roadLeft, m_height));
    m_road.setPosition(m_roadLeft, 0);
    m_road.setFillColor(Color(40, 40, 40));

    // Lane markings
    float laneWidth = (m_roadRight - m_roadLeft) / m_numLanes;
    for (int i = 1; i < m_numLanes; i++) {
        for (int j = 0; j < 10; j++) {
            RectangleShape mark(Vector2f(4, 40));
            mark.setFillColor(Color::White);
            mark.setPosition(m_roadLeft + i * laneWidth - 2,
                             j * 100.f);
            m_laneMarkings.push_back(mark);
        }
    }

    // HUD texts
    m_scoreText.setFont(m_font);
    m_scoreText.setCharacterSize(18);
    m_scoreText.setFillColor(Color::White);
    m_scoreText.setPosition(10, 10);

    m_speedText.setFont(m_font);
    m_speedText.setCharacterSize(18);
    m_speedText.setFillColor(Color::Yellow);
    m_speedText.setPosition(350, 10);

    m_messageText.setFont(m_font);
    m_messageText.setCharacterSize(28);
    m_messageText.setFillColor(Color::White);

    m_diffText.setFont(m_font);
    m_diffText.setCharacterSize(16);
    m_diffText.setFillColor(Color::Cyan);
    m_diffText.setPosition(10, 40);

    // Audio
    if (m_collisionBuf.loadFromFile("assets/sound/collision.wav"))
        m_collisionSound.setBuffer(m_collisionBuf);

    if (m_bgMusic.openFromFile("assets/sound/background.wav")) {
        m_bgMusic.setLoop(true);
        m_bgMusic.setVolume(40);
    }

    restartGame();
}

void Game::restartGame() {
    m_score      = 0;
    m_speedLevel = 1.0f;
    m_enemies.clear();

    // Difficulty settings
    switch (m_difficulty) {
        case Difficulty::EASY:
            m_enemyBaseSpeed  = 150.f;
            m_spawnInterval   = 2.0f;
            break;
        case Difficulty::MEDIUM:
            m_enemyBaseSpeed  = 220.f;
            m_spawnInterval   = 1.4f;
            break;
        case Difficulty::HARD:
            m_enemyBaseSpeed  = 300.f;
            m_spawnInterval   = 0.9f;
            break;
    }

    m_player = std::make_unique<PlayerCar>(
        m_width / 2, m_height - 120,
        m_roadLeft, m_roadRight
    );

    m_clock.restart();
    m_spawnClock.restart();
    m_scoreClock.restart();
}

float Game::getLaneX(int lane) {
    float laneWidth = (m_roadRight - m_roadLeft) / m_numLanes;
    return m_roadLeft + lane * laneWidth + laneWidth / 2;
}

std::string Game::randomEnemyTexture() {
    return m_enemyTextures[rand() % m_enemyTextures.size()];
}

void Game::spawnEnemy() {
    int lane = rand() % m_numLanes;
    float x = getLaneX(lane);

    // Randomize speed based on difficulty
    float speedVariance = 0.f;
    if (m_difficulty == Difficulty::HARD)
        speedVariance = (rand() % 100) - 50;
    else if (m_difficulty == Difficulty::MEDIUM)
        speedVariance = (rand() % 60) - 30;

    float speed = (m_enemyBaseSpeed + speedVariance) * m_speedLevel;

    m_enemies.push_back(std::make_unique<EnemyCar>(
        x, -120.f, speed,
        randomEnemyTexture(), m_height
    ));
}

void Game::checkCollisions() {
    FloatRect playerBounds = m_player->getPosition();
    // Shrink hitbox slightly for fairness
    playerBounds.left   += 8;
    playerBounds.top    += 8;
    playerBounds.width  -= 16;
    playerBounds.height -= 16;

    for (auto& enemy : m_enemies) {
        FloatRect enemyBounds = enemy->getPosition();
        enemyBounds.left   += 8;
        enemyBounds.top    += 8;
        enemyBounds.width  -= 16;
        enemyBounds.height -= 16;

        if (playerBounds.intersects(enemyBounds)) {
            m_collisionSound.play();
            m_bgMusic.stop();
            m_state = GameState::GAMEOVER;
            return;
        }
    }
}

void Game::updateDifficulty() {
    // Increase speed every 10 seconds
    float elapsed = m_scoreClock.getElapsedTime().asSeconds();
    m_speedLevel = 1.0f + elapsed / 30.0f;

    // Increase traffic density over time
    if (elapsed > 30.f)       m_spawnInterval = (m_difficulty == Difficulty::HARD) ? 0.5f : 0.8f;
    else if (elapsed > 15.f)  m_spawnInterval = (m_difficulty == Difficulty::HARD) ? 0.7f : 1.0f;
}

void Game::updateLaneMarkings(float dt) {
    m_markingOffset += 300.f * dt;
    if (m_markingOffset > 100.f) m_markingOffset = 0.f;

    float laneWidth = (m_roadRight - m_roadLeft) / m_numLanes;
    int idx = 0;
    for (int i = 1; i < m_numLanes; i++) {
        for (int j = 0; j < 10; j++) {
            m_laneMarkings[idx].setPosition(
                m_roadLeft + i * laneWidth - 2,
                j * 100.f + m_markingOffset - 100.f
            );
            idx++;
        }
    }
}

void Game::processEvents() {
    Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == Event::Closed)
            m_window.close();

        if (event.type == Event::KeyPressed) {
            if (m_state == GameState::MENU) {
                if (event.key.code == Keyboard::Num1)
                    { m_difficulty = Difficulty::EASY;   restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
                if (event.key.code == Keyboard::Num2)
                    { m_difficulty = Difficulty::MEDIUM; restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
                if (event.key.code == Keyboard::Num3)
                    { m_difficulty = Difficulty::HARD;   restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
            }
            else if (m_state == GameState::PLAYING) {
                if (event.key.code == Keyboard::P)
                    m_state = GameState::PAUSED;
                if (event.key.code == Keyboard::Escape)
                    m_window.close();
            }
            else if (m_state == GameState::PAUSED) {
                if (event.key.code == Keyboard::P)
                    m_state = GameState::PLAYING;
            }
            else if (m_state == GameState::GAMEOVER) {
                if (event.key.code == Keyboard::R)
                    { restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
                if (event.key.code == Keyboard::M)
                    m_state = GameState::MENU;
            }
        }
    }

    // Held keys for movement
    if (m_state == GameState::PLAYING) {
        if (Keyboard::isKeyPressed(Keyboard::Left)  || Keyboard::isKeyPressed(Keyboard::A))
            m_player->moveLeft();
        else
            m_player->stopLeft();

        if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
            m_player->moveRight();
        else
            m_player->stopRight();
    }
}

void Game::update(float dt) {
    if (m_state != GameState::PLAYING) return;

    m_player->update(dt);

    // Spawn enemies
    if (m_spawnClock.getElapsedTime().asSeconds() >= m_spawnInterval) {
        spawnEnemy();
        m_spawnClock.restart();
    }

    // Update enemies
    for (auto& e : m_enemies) e->update(dt);

    // Remove off-screen enemies & add score
    auto& v = m_enemies;
    for (auto it = v.begin(); it != v.end(); ) {
        if ((*it)->isOffScreen()) {
            m_score++;
            it = v.erase(it);
        } else ++it;
    }

    updateDifficulty();
    updateLaneMarkings(dt);
    checkCollisions();

    // HUD strings
    std::ostringstream ss;
    ss << "SCORE: " << m_score;
    m_scoreText.setString(ss.str());

    std::ostringstream ss2;
    ss2 << "SPEED: " << std::fixed << std::setprecision(1) << m_speedLevel;
    m_speedText.setString(ss2.str());

    std::string diffStr = "EASY";
    if (m_difficulty == Difficulty::MEDIUM) diffStr = "MEDIUM";
    if (m_difficulty == Difficulty::HARD)   diffStr = "HARD";
    m_diffText.setString("DIFF: " + diffStr);
}

void Game::drawRoad() {
    m_window.draw(m_road);
    for (auto& mark : m_laneMarkings)
        m_window.draw(mark);
}

void Game::drawHUD() {
    m_window.draw(m_scoreText);
    m_window.draw(m_speedText);
    m_window.draw(m_diffText);
}

void Game::drawMenu() {
    m_window.clear(Color(20, 20, 20));

    auto center = [&](Text& t, float y) {
        FloatRect r = t.getLocalBounds();
        t.setOrigin(r.left + r.width / 2, r.top + r.height / 2);
        t.setPosition(m_width / 2, y);
    };

    Text title("CAR DODGE", m_font, 36);
    title.setFillColor(Color::Yellow);
    center(title, 150);

    Text sub("Select Difficulty:", m_font, 20);
    sub.setFillColor(Color::White);
    center(sub, 280);

    Text e("[1] EASY", m_font, 22);   e.setFillColor(Color::Green);  center(e, 340);
    Text med("[2] MEDIUM", m_font, 22); med.setFillColor(Color::Yellow); center(med, 400);
    Text h("[3] HARD", m_font, 22);   h.setFillColor(Color::Red);    center(h, 460);

    m_window.draw(title);
    m_window.draw(sub);
    m_window.draw(e);
    m_window.draw(med);
    m_window.draw(h);
}

void Game::drawGameOver() {
    auto center = [&](Text& t, float y) {
        FloatRect r = t.getLocalBounds();
        t.setOrigin(r.left + r.width / 2, r.top + r.height / 2);
        t.setPosition(m_width / 2, y);
    };

    // Dim overlay
    RectangleShape overlay(Vector2f(m_width, m_height));
    overlay.setFillColor(Color(0, 0, 0, 160));
    m_window.draw(overlay);

    Text go("GAME OVER", m_font, 36);
    go.setFillColor(Color::Red);
    center(go, 300);

    std::ostringstream ss;
    ss << "Score: " << m_score;
    Text sc(ss.str(), m_font, 24);
    sc.setFillColor(Color::White);
    center(sc, 370);

    Text restart("[R] Restart  [M] Menu", m_font, 18);
    restart.setFillColor(Color::Yellow);
    center(restart, 440);

    m_window.draw(go);
    m_window.draw(sc);
    m_window.draw(restart);
}

void Game::drawPaused() {
    RectangleShape overlay(Vector2f(m_width, m_height));
    overlay.setFillColor(Color(0, 0, 0, 140));
    m_window.draw(overlay);

    Text p("PAUSED", m_font, 36);
    p.setFillColor(Color::Cyan);
    FloatRect r = p.getLocalBounds();
    p.setOrigin(r.left + r.width / 2, r.top + r.height / 2);
    p.setPosition(m_width / 2, m_height / 2);

    Text resume("[P] Resume", m_font, 20);
    resume.setFillColor(Color::White);
    FloatRect r2 = resume.getLocalBounds();
    resume.setOrigin(r2.left + r2.width / 2, r2.top + r2.height / 2);
    resume.setPosition(m_width / 2, m_height / 2 + 60);

    m_window.draw(p);
    m_window.draw(resume);
}

void Game::render() {
    // Calculate letterbox view
    float windowWidth  = m_window.getSize().x;
    float windowHeight = m_window.getSize().y;
    float gameAspect   = 600.f / 800.f;
    float winAspect    = windowWidth / windowHeight;

    FloatRect viewport;
    if (winAspect > gameAspect) {
        // Window wider than game — black bars on sides
        float ratio = gameAspect / winAspect;
        viewport = FloatRect((1.f - ratio) / 2.f, 0.f, ratio, 1.f);
    } else {
        // Window taller than game — black bars on top/bottom
        float ratio = winAspect / gameAspect;
        viewport = FloatRect(0.f, (1.f - ratio) / 2.f, 1.f, ratio);
    }

    m_gameView.setViewport(viewport);
    m_window.setView(m_gameView);

    // rest of render code below...
    if (m_state == GameState::MENU) {
        drawMenu();
        m_window.display();
        return;
    }

    m_window.clear(Color(10, 10, 10));
    drawRoad();

    for (auto& e : m_enemies)
        m_window.draw(e->getShape());

    m_window.draw(m_player->getShape());
    drawHUD();

    if (m_state == GameState::PAUSED)   drawPaused();
    if (m_state == GameState::GAMEOVER) drawGameOver();

    m_window.display();
}

void Game::run() {
    while (m_window.isOpen()) {
        float dt = m_clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}