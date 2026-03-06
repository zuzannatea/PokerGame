#include "uicontroller.h"
#include "gamelogic.h"
#include "uiinteractibles.h"


UIController::UIController(PokerGame* game, sf::RenderWindow& window, sf::Font& font) : m_game(game),
m_window(window), m_font(font) {
    m_currentState = new StartScreen(m_game, m_window, m_font);
    m_chatbox = new ChatBox();
}

UIController::~UIController() {
    delete m_chatbox;
    delete m_currentState;
    delete m_nextState;
}
void UIController::SetState(const std::string& stateName) {
    if (stateName == "startScreen") {
        delete m_nextState;
        m_nextState = new StartScreen(m_game, m_window, m_font);
    }
    else if (stateName == "startingBetScreen") {
        delete m_nextState;

        m_nextState = new StartingBetScreen(m_game, m_window, m_font);
    }
    else if (stateName == "bettingScreen") {
        delete m_nextState;

        m_nextState = new BettingScreen(m_game, m_window, m_font);
    }
    else if (stateName == "raisingScreen") {
        delete m_nextState;

        m_nextState = new RaisingScreen(m_game, m_window, m_font);
    }
    else if (stateName == "resultsScreen") {
        delete m_nextState;

        m_nextState = new ResultsScreen(m_game, m_window, m_font);
    }
    else if (stateName == "finalScoreScreen") {
        delete m_nextState;
        m_nextState = new FinalScreen(m_game, m_window, m_font);
    }
}
void UIController::Update() {
    if (m_nextState != nullptr) {
        delete m_currentState;
        m_currentState = m_nextState;
        m_nextState = nullptr;
    }
}

void UIController::Draw() {
    m_currentState->Draw(m_window);
    m_chatbox->displayChatBox(m_window, m_font);
    // window.display();
}

void UIController::OnEvent(sf::Event& event) {
    if (event.is<sf::Event::MouseButtonPressed>()) {
        m_currentState->OnMouseButtonPressed(static_cast<sf::Vector2f>(sf::Mouse::getPosition(m_window)));
    }
    if (event.is<sf::Event::TextEntered>()) {
        if (const auto* textEvent = event.getIf<sf::Event::TextEntered>()) {
            m_currentState->OnTextEntered(*textEvent);
        }
    }
}

