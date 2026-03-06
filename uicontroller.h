#pragma once
#include <SFML/Graphics.hpp>
#include <string>
class PokerGame;
class UIState;
class ChatBox;


class UIController {
public:
    UIController(PokerGame* game, sf::RenderWindow& window, sf::Font& font);
    ~UIController();

    void SetState(const std::string& stateName);
    void Draw();
    void Update();
    void OnEvent(sf::Event& event);
    ChatBox* GetChatbox() { return m_chatbox; }

private:
    UIState* m_currentState = nullptr;
    UIState* m_nextState = nullptr;
    PokerGame* m_game;
    sf::RenderWindow& m_window;
    sf::Font& m_font;
    ChatBox* m_chatbox;

};

