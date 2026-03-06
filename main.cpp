#include <optional>
#include <SFML/Graphics.hpp>
#include "gamelogic.h"
#include <ctime>



int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Poker Game");
    sf::Font font("assets/fonts/bitcount.ttf");
    srand(static_cast<unsigned int>(time(nullptr)));
    //for rand
    if (!font.openFromFile("assets/fonts/bitcount.ttf")) {
        return -1; 
    }
    PokerGame game(window, font);

    while (true) {
        window.clear(sf::Color(0, 120, 0));
        while (std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            sf::Event fullEvent = event.value();
            game.HandleEvent(fullEvent);
        }
        game.Update();

        game.Draw(window);
        window.display();

    }

    return 0;
}