#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "round.h"
#include "players.h"

enum class GameProgress { Start, Preflop, Flop, Turn, River, Showdown, End };

class UIController; //froward delcaration

class PokerGame {
public:
    ~PokerGame();
    PokerGame(sf::RenderWindow& window, sf::Font& font);
    void CheckForBankrupcy();
    void EnterBet();
    void AdvanceGameProgress();
    void ResetGameProgress();
    void FinishGameProgress();
    void TryBettingGameProgress();
    void PlayerCheck();
    void PlayerRaise(int raiseAmount);
    void PlayerFold();
    void AIFold();
    void AIRaiseResponse(int raiseAmount);
    void AICheckResponse();

    void Restart();
    void HandleEvent(sf::Event event);
    void Draw(sf::RenderWindow& window);
    void Update();
    void Quit();
    RoundState& getGameState();


private:
    std::mt19937 rng;
    GameProgress gameProgress;
    RoundState roundState;
    Player* player;
    AIPlayer* aiPlayer;
    UIController* uiController;
    sf::RenderWindow& window;
    sf::Font& font;
};

