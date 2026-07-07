#pragma once

#include "scene.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <functional>
#include <vector>
#include "ball.h"
#include "player.h"
#include "ai_player.h"

class PauseOverlay;

class MatchScene : public Scene
{
public:
    MatchScene(const sf::Font& font);
    ~MatchScene();

    void setPlayers(int p1Type, int p2Type);
    void setSinglePlayer(bool sp) { singlePlayer = sp; }
    void restartMatch();
    int getPlayer1Type() const { return player1Type; }
    int getPlayer2Type() const { return player2Type; }

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

    std::function<void(int score1, int score2)> onGameFinished;
    std::function<void()> onBackToMenu;

private:
    void resetPositions();
    void collision();
    void checkGoalAndScore();
    void togglePause();

    const sf::Font& font;
    Player player1;
    Player player2;
    Ball ball;

    sf::Texture bgTexture;
    std::vector<sf::Texture> headTextures;
    std::vector<sf::Texture> bodyTextures;
    sf::RectangleShape bgRect;

    int player1Type = 0, player2Type = 0;
    int score1 = 0, score2 = 0;
    float remainingMs = 90000.0f;
    bool matchFinished = false;
    bool p1KickPressed = false, p2KickPressed = false;

    // Single player / pause
    bool singlePlayer = false;
    bool paused = false;
    AIPlayer aiPlayer;
    PauseOverlay* pauseOverlay = nullptr;
};