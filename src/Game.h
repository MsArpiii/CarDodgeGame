#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include "PlayerCar.h"
#include "EnemyCar.h"

using namespace sf;

enum class Difficulty { EASY, MEDIUM, HARD };
enum class GameState { MENU, PLAYING, PAUSED, GAMEOVER };

class Game {
private:
    // Window
    RenderWindow m_window;
    float m_width  = 600.f;
    float m_height = 800.f;

    // Road boundaries
    float m_roadLeft  = 100.f;
    float m_roadRight = 500.f;
    int   m_numLanes  = 4;

    // Game objects
    std::unique_ptr<PlayerCar> m_player;
    std::vector<std::unique_ptr<EnemyCar>> m_enemies;

    // Timing
    Clock m_clock;
    Clock m_spawnClock;
    Clock m_scoreClock;

    // Game state
    GameState  m_state      = GameState::MENU;
    Difficulty m_difficulty = Difficulty::MEDIUM;
    int   m_score       = 0;
    float m_speedLevel  = 1.0f;
    float m_spawnInterval = 1.5f;
    float m_enemyBaseSpeed = 200.f;

    // Road visuals
    RectangleShape m_road;
    std::vector<RectangleShape> m_laneMarkings;
    float m_markingOffset = 0.f;

    // Game visuals
    View m_gameView;

    // HUD
    Font m_font;
    Text m_scoreText;
    Text m_speedText;
    Text m_messageText;
    Text m_diffText;

    // Audio
    SoundBuffer m_collisionBuf;
    Sound       m_collisionSound;
    Music       m_bgMusic;

    // Enemy textures list
    std::vector<std::string> m_enemyTextures;

    // Methods
    void processEvents();
    void update(float dt);
    void render();

    void spawnEnemy();
    void checkCollisions();
    void updateDifficulty();
    void updateLaneMarkings(float dt);
    void drawRoad();
    void drawHUD();
    void drawMenu();
    void drawGameOver();
    void drawPaused();
    void restartGame();
    void showDifficultyMenu();

    float getLaneX(int lane);
    std::string randomEnemyTexture();

public:
    Game();
    void run();
};