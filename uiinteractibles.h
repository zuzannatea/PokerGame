#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include "graphics.h"
#include <vector>

class PokerGame;

class UIElement {
public:
    virtual ~UIElement() = default;

    virtual void Draw(sf::RenderWindow& window) 
        
        
        = 0;
    virtual void OnMouseClicked(const sf::Vector2f& mousePos);
};

class Button : public UIElement {
public:
    Button() = default;

    Button(const sf::Vector2f& size, const sf::Vector2f& position,
        const std::string& text, const sf::Font& font,
        const sf::Color& color = sf::Color::White);
    void Draw(sf::RenderWindow& window)  override;

    void OnMouseClicked(const sf::Vector2f& mousePos) override;

    void OnClick(const std::function<void()> lambda);

private:
    sf::RectangleShape m_shape;
    sf::Text m_label;
    std::function<void()> m_onClick;
};

class Input : public UIElement {
public:
    Input(sf::Vector2f size, sf::Vector2f position, sf::Font& font, int characterSize);

    void Draw(sf::RenderWindow& window)  override;

    void OnTextEntered(std::string input);
    int ReturnIntegerValue();
    std::string getValue();
    void clear();
    void getText(std::string input);


private:
    sf::RectangleShape m_shape;
    sf::Text m_label;
    std::string m_value = "";

};

class UIState {
public:
    virtual ~UIState();

    virtual void Draw(sf::RenderWindow& window);

    void OnMouseButtonPressed(const sf::Vector2f& mousePosition);
    virtual void OnTextEntered(const sf::Event::TextEntered& textEvent);

protected:
    std::vector<UIElement*> m_elements;
    std::function<void(sf::RenderWindow&)> m_customDraw;

};

class StartScreen : public UIState {
public:
    StartScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font);
};


class StartingBetScreen : public UIState {
public:
    StartingBetScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font);
};

class BettingScreen : public UIState {
public:
    BettingScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font);
};

class RaisingScreen : public UIState {
public:
    RaisingScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font);
    void OnTextEntered(const sf::Event::TextEntered& textEvent) override;
private:
    Input* inputField = nullptr;
};

class ResultsScreen : public UIState {
public:
    ResultsScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font);
};
class FinalScreen : public UIState {
public:
    FinalScreen(PokerGame* game, sf::RenderWindow& window, sf::Font& font);
};
