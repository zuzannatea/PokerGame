#include "uiinteractibles.h"
#include "gamelogic.h"

void UIElement::OnMouseClicked(const sf::Vector2f& mousePos) {};

Button::Button(const sf::Vector2f& size, const sf::Vector2f& position,
        const std::string& text, const sf::Font& font,
        const sf::Color& color) : m_label(font, text)
    {
        m_shape.setSize(size);
        m_shape.setPosition(position);
        m_shape.setFillColor(color);
        sf::FloatRect bounds = m_shape.getLocalBounds();
        m_shape.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                          bounds.position.y + bounds.size.y / 2.f });

        m_label.setCharacterSize(20);
        m_label.setFillColor(sf::Color::Black);

        sf::FloatRect boundsLabel = m_label.getLocalBounds();
        m_label.setOrigin({ boundsLabel.position.x + boundsLabel.size.x / 2.f,
                          boundsLabel.position.y + boundsLabel.size.y / 2.f });
        m_label.setPosition(position);

    }

void Button::Draw(sf::RenderWindow& window)   {

        window.draw(m_shape);
        window.draw(m_label);
    }

void Button::OnMouseClicked(const sf::Vector2f& mousePos)  {
        bool wasClicked = m_shape.getGlobalBounds().contains(mousePos);
        if (wasClicked) {
            m_onClick();
        }
    }

void Button::OnClick(const std::function<void()> lambda) {
        m_onClick = lambda;
    }


Input::Input(sf::Vector2f size, sf::Vector2f position, sf::Font& font, int characterSize = 20)
        : m_label(font) {
        m_shape.setSize(size);
        m_shape.setPosition(position);
        m_shape.setFillColor(sf::Color(200, 200, 200));

        m_label.setCharacterSize(characterSize);
        m_label.setFillColor(sf::Color::Black);
        m_label.setPosition(position);
    }

void Input::Draw(sf::RenderWindow& window)   {
        window.draw(m_shape);
        window.draw(m_label);
    }

void Input::OnTextEntered(std::string input) {
        m_value += input;
        m_label.setString(m_value);

    }
int Input::ReturnIntegerValue() {
        int integerValue = 0;
        if (!m_value.empty()) {
            integerValue = std::stoi(m_value);
        }
        return integerValue;
    }
std::string Input::getValue() {
        return m_value;
    }
void Input::clear() {
        m_value.clear();
        m_label.setString("");
    }
void Input::getText(std::string input) {
        m_value += input;
        m_label.setString(m_value);
    }




UIState::~UIState() {
        for (UIElement* element : m_elements) {
            delete element;
        }
    }

void UIState::Draw(sf::RenderWindow& window) {
    if (m_customDraw) m_customDraw(window);

        for (UIElement* element : m_elements) {
            element->Draw(window);
        }
    }


void UIState::OnMouseButtonPressed(const sf::Vector2f& mousePosition) {
        for (UIElement* element : m_elements) {
            element->OnMouseClicked(mousePosition);
        }
    }
void UIState::OnTextEntered(const sf::Event::TextEntered& textEvent) {};


 StartScreen::StartScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font) {
        sf::Vector2u windowSize = window.getSize();
        sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y));

        Button* startButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x * 0.5f, windowSizeF.y * 0.7f),
            std::string("Start Game"), font);

        startButton->OnClick([game]() -> void { game->AdvanceGameProgress(); });
        m_elements.push_back(startButton);

        m_customDraw = [&font, game](sf::RenderWindow& w) {
            drawStartScreen(w, font);
            };
    }


StartingBetScreen::StartingBetScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font) {
        sf::Vector2u windowSize = window.getSize();
        sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y));

        Button* startButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x * 0.5f + 100, windowSizeF.y * 0.7f),
            std::string("Yes"), font);

        startButton->OnClick([game]() -> void { game->EnterBet(); });
        m_elements.push_back(startButton);

        Button* quitButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x * 0.5f - 100, windowSizeF.y * 0.7f),
            std::string("No"), font);
        quitButton->OnClick([game]() -> void { game->ResetGameProgress(); });
        m_elements.push_back(quitButton);

        m_customDraw = [&font, game](sf::RenderWindow& w) {
            drawStartingBetScreen(w, font, game->getGameState());
            };
    }

BettingScreen::BettingScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font) {
        sf::Vector2u windowSize = window.getSize();
        sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y));

        Button* checkButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x * 0.5f, windowSizeF.y * 0.65f),
            std::string("Check"), font);

        checkButton->OnClick([game]() -> void { game->PlayerCheck(); });
        m_elements.push_back(checkButton);

        Button* raiseButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x * 0.5f, windowSizeF.y * 0.75f),
            std::string("Raise"), font);

        raiseButton->OnClick([game]() -> void { game->TryBettingGameProgress(); });
        m_elements.push_back(raiseButton);

        Button* foldButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x * 0.5f, windowSizeF.y * 0.85f),
            std::string("Fold"), font);
        foldButton->OnClick([game]() -> void { game->PlayerFold(); });
        m_elements.push_back(foldButton);

        m_customDraw = [&font, game](sf::RenderWindow& w) {
            drawBettingScreen(w, font, game->getGameState());
            };
    }

    RaisingScreen::RaisingScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font) {
        sf::Vector2u windowSize = window.getSize();
        sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y));

        Input* inputField = new Input(sf::Vector2f(200.f, 30.f),
            sf::Vector2f(300.f, 300.f), font);
        this->inputField = inputField;
        m_elements.push_back(inputField);


        Button* submitButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x * 0.5f, windowSizeF.y * 0.65f ),
            std::string("Submit"), font);

        submitButton->OnClick([game, inputField]() -> void {
            int raiseAmount = inputField->ReturnIntegerValue();
            game->PlayerRaise(raiseAmount);
            });
        m_elements.push_back(submitButton);


        m_customDraw = [&font, game](sf::RenderWindow& w) {
            drawRaisingScreen(w, font, game->getGameState());
            };
    }
    void RaisingScreen::OnTextEntered(const sf::Event::TextEntered& textEvent) {
        if (inputField) {
            if (textEvent.unicode == 8) {
                std::string value = inputField->getValue();
                if (!value.empty()) {
                    value.pop_back();
                    inputField->clear();
                    inputField->getText(value);
                }
            }
            else if (textEvent.unicode >= '0' && textEvent.unicode <= '9') {
                inputField->getText(std::string(1, static_cast<char>(textEvent.unicode)));
            }
        }
    }

ResultsScreen::ResultsScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font) {
        sf::Vector2u windowSize = window.getSize();
        sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y));

        Button* playAgainButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x / 2.f - 80.f, 540.f),
            std::string("Yes"), font);

        playAgainButton->OnClick([game]() -> void { game->ResetGameProgress(); });
        m_elements.push_back(playAgainButton);

        Button* quitButton = new Button(sf::Vector2f(150.f, 50.f),
            sf::Vector2f(windowSizeF.x / 2.f + 80.f, 540.f),
            std::string("No"), font);

        quitButton->OnClick([game]() -> void { game->Quit(); });
        m_elements.push_back(quitButton);

        m_customDraw = [&font, game](sf::RenderWindow& w) {
            drawResultsScreen(w, font, game->getGameState());
            };
    }


FinalScreen::FinalScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font) {
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y));

    Button* playAgainButton = new Button(sf::Vector2f(150.f, 50.f),
        sf::Vector2f(windowSizeF.x / 2.f - 80.f, 540.f),
        std::string("Play Again"), font);

    playAgainButton->OnClick([game]() -> void { game->Restart(); });
    m_elements.push_back(playAgainButton);

    Button* quitButton = new Button(sf::Vector2f(150.f, 50.f),
        sf::Vector2f(windowSizeF.x / 2.f + 80.f, 540.f),
        std::string("Quit"), font);

    quitButton->OnClick([game]() -> void { game->Quit(); });
    m_elements.push_back(quitButton);

    m_customDraw = [&font, game](sf::RenderWindow& w) {
        drawFinalScoreScreen(w, font, game->getGameState());
        };
}
