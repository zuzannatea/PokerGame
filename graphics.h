#pragma once
#include <string>
#include <SFML/Graphics.hpp>
class ChatBox {
private:
    std::string user_msg = "";
    std::string computer_msg = "";
    bool toggle = false;
public:

    void modifyUserMessage(std::string input);
    void modifyComputerMessage(std::string input);
    std::string viewUserMessage();
    std::string viewComputerMessage();
    void displayChatBox(sf::RenderWindow& window, sf::Font& font);
    void toggleChatBox(bool signal);
};

struct RoundState;
//forward-declare

void drawStartScreen(sf::RenderWindow& window, const sf::Font& font);
void drawStartingBetScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round);
void drawBettingScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round);
void drawRaisingScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round);
void drawResultsScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round);
void drawFinalScoreScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round);


