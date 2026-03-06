#include "graphics.h"
#include "round.h"

void drawStartScreen(sf::RenderWindow &window, const sf::Font& font) {
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y));


    sf::Text beginGameText(font);
    beginGameText.setStyle(sf::Text::Bold);
    beginGameText.setString("Begin game!");
    beginGameText.setCharacterSize(74);
    beginGameText.setFillColor(sf::Color::Black);
    beginGameText.setPosition({ 170.f, 100 });

    window.draw(beginGameText);

    return;
}
void drawStartingBetScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round) {
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y));

    sf::Text yourCardsText(font);
    yourCardsText.setString("Your cards are...");
    yourCardsText.setCharacterSize(36);
    yourCardsText.setFillColor(sf::Color::White);
    sf::FloatRect yourCardsTextBounds = yourCardsText.getLocalBounds();
    yourCardsText.setOrigin({ yourCardsTextBounds.position.x + yourCardsTextBounds.size.x / 2.f,
                      yourCardsTextBounds.position.y + yourCardsTextBounds.size.y / 2.f });

    yourCardsText.setPosition({ windowSizeF.x * 0.5f, windowSizeF.y * 0.1f });

    for (int i = 0; i < 2; i++) {
        sf::RectangleShape cardBox({ 80.f, 145.f });
        cardBox.setFillColor(sf::Color::White);
        //cardBox.setOutlineColor(sf::Color::Black);
        cardBox.setOutlineThickness(2.f);

        sf::FloatRect cardBounds = cardBox.getLocalBounds();
        cardBox.setOrigin({ cardBounds.position.x + cardBounds.size.x / 2.f,
                            cardBounds.position.y + cardBounds.size.y / 2.f });

        cardBox.setPosition({ 300.f + i * 160.f, 180.f });
        window.draw(cardBox);

        sf::Text cardText(font);
        cardText.setString(RankToString(round.playerHand[i].rank) + "\nof\n" + SuitToString(round.playerHand[i].suit));
        cardText.setCharacterSize(14);
        cardText.setFillColor(sf::Color::Black);

        sf::FloatRect cardTextBounds = cardText.getLocalBounds();
        cardText.setOrigin({ cardTextBounds.position.x + cardTextBounds.size.x / 2.f,
                             cardTextBounds.position.y + cardTextBounds.size.y / 2.f });

        cardText.setPosition(cardBox.getPosition());
        window.draw(cardText);
    }

    sf::Text doYouWantToBet(font);
    doYouWantToBet.setString("Do you want to place a \n starting bet of $10?");
    doYouWantToBet.setCharacterSize(24);
    doYouWantToBet.setFillColor(sf::Color::White);
    doYouWantToBet.setPosition({ 235.f, 275.f });



    sf::Text playerChipsText(font);
    playerChipsText.setString("Player chips");
    playerChipsText.setCharacterSize(18);
    playerChipsText.setFillColor(sf::Color::White);
    playerChipsText.setPosition({ 600.f, 525.f });

    sf::CircleShape playerChipsCircle(12.f);
    playerChipsCircle.setFillColor(sf::Color::Yellow);
    playerChipsCircle.setPosition({ 600.f, 555.f });

    sf::Text playerChipsAmountText(font);
    playerChipsAmountText.setString(std::to_string(round.playerChips));
    playerChipsAmountText.setCharacterSize(18);
    playerChipsAmountText.setFillColor(sf::Color::White);
    playerChipsAmountText.setPosition({ 650.f, 555.f });


    window.draw(yourCardsText);
    window.draw(doYouWantToBet);
    window.draw(playerChipsText);
    window.draw(playerChipsCircle);
    window.draw(playerChipsAmountText);

    return;
}

void drawBettingScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round) {
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y));

    sf::Text playerChipsText(font);
    playerChipsText.setString("Player chips");
    playerChipsText.setCharacterSize(18);
    playerChipsText.setFillColor(sf::Color::White);
    playerChipsText.setPosition({ 600.f, 525.f });

    sf::CircleShape playerChipsCircle(12.f);
    playerChipsCircle.setFillColor(sf::Color::Yellow);
    playerChipsCircle.setPosition({ 600.f, 555.f });

    sf::Text playerChipsAmountText(font);
    playerChipsAmountText.setString(std::to_string(round.playerChips));
    playerChipsAmountText.setCharacterSize(18);
    playerChipsAmountText.setFillColor(sf::Color::White);
    playerChipsAmountText.setPosition({ 650.f, 555.f });

    window.draw(playerChipsText);
    window.draw(playerChipsCircle);
    window.draw(playerChipsAmountText);


    sf::Text title(font);
    title.setString("Revealed community cards: ");
    title.setCharacterSize(36);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Italic);

    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({ titleBounds.position.x + titleBounds.size.x / 2.f,
                      titleBounds.position.y + titleBounds.size.y / 2.f });
    //the focus point of the text!!
    title.setPosition({ windowSizeF.x/2.f,
                        windowSizeF.y/10.f });



    window.draw(title);


    float first_position = 0.22;
    sf::RectangleShape cards[5];
    for (int i = 0; i < 5; i++) {
        cards[i] = sf::RectangleShape({ 85.f, 155.f });
        cards[i].setFillColor(sf::Color::White);
        sf::FloatRect cardBounds = cards[i].getLocalBounds();
        cards[i].setOrigin({ cardBounds.position.x + cardBounds.size.x / 2.f,
                          cardBounds.position.y + cardBounds.size.y / 2.f });
        cards[i].setPosition({ (windowSizeF.x * first_position) + (cardBounds.size.x / 2.f),
            windowSizeF.y / 2.5f });
        first_position = first_position + 0.12f;
    }
    for (int i = 0; i < round.revealedCommunity; i++) {

        window.draw(cards[i]);
        sf::Text cardText(font);
        cardText.setString(RankToString(round.community[i].rank) + "\nof\n" + SuitToString(round.community[i].suit));
        cardText.setCharacterSize(12);
        sf::Vector2f pos = cards[i].getPosition();
        sf::FloatRect cardtextBounds = cardText.getLocalBounds();
        cardText.setOrigin({ cardtextBounds.position.x + cardtextBounds.size.x / 2.f,
                          cardtextBounds.position.y + cardtextBounds.size.y / 2.f });

        cardText.setPosition(pos);
        cardText.setFillColor(sf::Color::Black);
        window.draw(cardText);
    }
    first_position = 0.8;


    sf::Text yourCards(font);
    yourCards.setString("Your cards");
    yourCards.setCharacterSize(14);
    yourCards.setFillColor(sf::Color::White);
    sf::FloatRect yourBounds = yourCards.getLocalBounds();
    yourCards.setOrigin({ yourBounds.position.x + yourBounds.size.x / 2.f,
                      yourBounds.position.y + yourBounds.size.y / 2.f });
    yourCards.setPosition({ (windowSizeF.x * first_position + 10.f),
                    windowSizeF.y - 260.f });
    window.draw(yourCards);
    for (int i = 0; i < 2; i++) {
        sf::RectangleShape playerCard({ 65.f, 135.f });
        playerCard.setFillColor(sf::Color::White);
        sf::FloatRect playerBounds = playerCard.getLocalBounds();
        playerCard.setOrigin({ playerBounds.position.x + playerBounds.size.x / 2.f,
                          playerBounds.position.y + playerBounds.size.y / 2.f });
        playerCard.setPosition({ (windowSizeF.x * first_position),
                        windowSizeF.y - 175.f });
        window.draw(playerCard);
        sf::Text cardText(font);
        cardText.setString(RankToString(round.playerHand[i].rank) + "\nof\n" + SuitToString(round.playerHand[i].suit));
        cardText.setCharacterSize(10);
        cardText.setFillColor(sf::Color::Black);
        sf::FloatRect cardTextBounds = cardText.getLocalBounds();
        cardText.setOrigin({ cardTextBounds.position.x + cardTextBounds.size.x / 2.f,
                          cardTextBounds.position.y + cardTextBounds.size.y / 2.f });
        cardText.setPosition({ (windowSizeF.x * first_position),
                        windowSizeF.y - 175.f });

        window.draw(cardText);
        first_position = first_position + 0.1;

    }

    return;
}

void drawRaisingScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round) {
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y));
    
    return;
}
void drawResultsScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round){
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y));
    sf::Text playerChipsText(font);
    playerChipsText.setString("Player chips");
    playerChipsText.setCharacterSize(18);
    playerChipsText.setFillColor(sf::Color::White);
    playerChipsText.setPosition({ 600.f, 525.f });

    sf::CircleShape playerChipsCircle(12.f);
    playerChipsCircle.setFillColor(sf::Color::Yellow);
    playerChipsCircle.setPosition({ 600.f, 555.f });

    sf::Text playerChipsAmountText(font);
    playerChipsAmountText.setString(std::to_string(round.playerChips));
    playerChipsAmountText.setCharacterSize(18);
    playerChipsAmountText.setFillColor(sf::Color::White);
    playerChipsAmountText.setPosition({ 650.f, 555.f });

    window.draw(playerChipsText);
    window.draw(playerChipsCircle);
    window.draw(playerChipsAmountText);


    // cmputer's cards (upper right corner) 
    sf::Text compCardsTitle(font);
    compCardsTitle.setString("Computer's cards\nare...");
    compCardsTitle.setCharacterSize(14);
    compCardsTitle.setFillColor(sf::Color::White);
    sf::FloatRect compTitleBounds = compCardsTitle.getLocalBounds();
    compCardsTitle.setOrigin({ compTitleBounds.position.x + compTitleBounds.size.x / 2.f,
        compTitleBounds.position.y + compTitleBounds.size.y / 2.f });
    compCardsTitle.setPosition({ windowSizeF.x - 125.f + 50.f, 30.f });
    window.draw(compCardsTitle);

    for (int i = 0; i < 2; i++) {
        sf::RectangleShape card({ 60.f, 115.f });
        card.setFillColor(sf::Color::White);
        sf::FloatRect cardBounds = card.getLocalBounds();
        card.setOrigin({ cardBounds.position.x + cardBounds.size.x / 2.f,
            cardBounds.position.y + cardBounds.size.y / 2.f });
        card.setPosition({ windowSizeF.x - 100.f + (i * 65.f), 125.f });
        window.draw(card);

        sf::Text cardText(font);
        cardText.setString(RankToString(round.computerHand[i].rank) + "\nof\n" + SuitToString(round.computerHand[i].suit));
        cardText.setCharacterSize(12);
        cardText.setFillColor(sf::Color::Black);
        sf::FloatRect cardTextBounds = cardText.getLocalBounds();
        cardText.setOrigin({ cardTextBounds.position.x + cardTextBounds.size.x / 2.f,
            cardTextBounds.position.y + cardTextBounds.size.y / 2.f });
        cardText.setPosition(card.getPosition());
        window.draw(cardText);
    }

    // player's cards (upper left corner
    sf::Text playerCardsTitle(font);
    playerCardsTitle.setString("Your cards\nare...");
    playerCardsTitle.setCharacterSize(14);
    playerCardsTitle.setFillColor(sf::Color::White);
    sf::FloatRect playerTitleBounds = playerCardsTitle.getLocalBounds();
    playerCardsTitle.setOrigin({ playerTitleBounds.position.x + playerTitleBounds.size.x / 2.f,
        playerTitleBounds.position.y + playerTitleBounds.size.y / 2.f });
    playerCardsTitle.setPosition({ 90.f, 30.f });
    window.draw(playerCardsTitle);

    for (int i = 0; i < 2; i++) {
        sf::RectangleShape card({ 60.f, 115.f });
        card.setFillColor(sf::Color::White);
        sf::FloatRect cardBounds = card.getLocalBounds();
        card.setOrigin({ cardBounds.position.x + cardBounds.size.x / 2.f,
            cardBounds.position.y + cardBounds.size.y / 2.f });
        card.setPosition({ 50.f + (i * 65.f), 125.f });
        window.draw(card);

        sf::Text cardText(font);
        cardText.setString(RankToString(round.playerHand[i].rank) + "\nof\n" + SuitToString(round.playerHand[i].suit));
        cardText.setCharacterSize(12);
        cardText.setFillColor(sf::Color::Black);
        sf::FloatRect cardTextBounds = cardText.getLocalBounds();
        cardText.setOrigin({ cardTextBounds.position.x + cardTextBounds.size.x / 2.f,
            cardTextBounds.position.y + cardTextBounds.size.y / 2.f });
        cardText.setPosition(card.getPosition());
        window.draw(cardText);
    }

    //community cards (middle upper)
    sf::Text communityTitle(font);
    communityTitle.setString("Community cards are...");
    communityTitle.setCharacterSize(14);
    communityTitle.setFillColor(sf::Color::White);
    sf::FloatRect communityBounds = communityTitle.getLocalBounds();
    communityTitle.setOrigin({ communityBounds.position.x + communityBounds.size.x / 2.f,
        communityBounds.position.y + communityBounds.size.y / 2.f });
    communityTitle.setPosition({ windowSizeF.x / 2.f, 50.f });
    window.draw(communityTitle);

    float firstPos = 0.18f;
    for (int i = 0; i < 5; i++) {
        sf::RectangleShape card({ 85.f, 155.f });
        card.setFillColor(sf::Color::White);
        sf::FloatRect cardBounds = card.getLocalBounds();
        card.setOrigin({ cardBounds.position.x + cardBounds.size.x / 2.f,
            cardBounds.position.y + cardBounds.size.y / 2.f });
        card.setPosition({ 25 + windowSizeF.x * firstPos + cardBounds.size.x / 2.f, 150.f });
        window.draw(card);

        sf::Text cardText(font);
        cardText.setString(RankToString(round.community[i].rank) + "\nof\n" + SuitToString(round.community[i].suit));
        cardText.setCharacterSize(12);
        cardText.setFillColor(sf::Color::Black);
        sf::FloatRect cardTextBounds = cardText.getLocalBounds();
        cardText.setOrigin({ cardTextBounds.position.x + cardTextBounds.size.x / 2.f,
            cardTextBounds.position.y + cardTextBounds.size.y / 2.f });
        cardText.setPosition(card.getPosition());
        window.draw(cardText);

        firstPos += 0.12f;
    }

    //gand results 
    sf::Text playerHandText(font);
    playerHandText.setString("Your hand is: " + HandToString(round.playerResult.hand));
    playerHandText.setCharacterSize(18);
    playerHandText.setFillColor(sf::Color::White);
    sf::FloatRect playerHandBounds = playerHandText.getLocalBounds();
    playerHandText.setOrigin({ playerHandBounds.position.x + playerHandBounds.size.x / 2.f,
        playerHandBounds.position.y + playerHandBounds.size.y / 2.f });
    playerHandText.setPosition({ windowSizeF.x / 2.f, 300.f });
    window.draw(playerHandText);

    sf::Text computerHandText(font);
    computerHandText.setString("Computer's hand is: " + HandToString(round.computerResult.hand));
    computerHandText.setCharacterSize(18);
    computerHandText.setFillColor(sf::Color::White);
    sf::FloatRect compHandBounds = computerHandText.getLocalBounds();
    computerHandText.setOrigin({ compHandBounds.position.x + compHandBounds.size.x / 2.f,
        compHandBounds.position.y + compHandBounds.size.y / 2.f });
    computerHandText.setPosition({ windowSizeF.x / 2.f, 340.f });
    window.draw(computerHandText);


    std::string finalWinner;
    if (round.winner == 1) {
        finalWinner = "YOU";
    }
    else {
        finalWinner = "COMPUTER";
    }
    sf::Text winnerText(font);
    winnerText.setString(finalWinner + " WON THE POT!");
    winnerText.setCharacterSize(24);
    winnerText.setFillColor(sf::Color::Yellow);
    sf::FloatRect winnerBounds = winnerText.getLocalBounds();
    winnerText.setOrigin({ winnerBounds.position.x + winnerBounds.size.x / 2.f,
        winnerBounds.position.y + winnerBounds.size.y / 2.f });
    winnerText.setPosition({ windowSizeF.x / 2.f, 400.f });
    window.draw(winnerText);

    // play agai
    sf::Text playAgainText(font);
    playAgainText.setString("Play again?");
    playAgainText.setCharacterSize(22);
    playAgainText.setFillColor(sf::Color::White);
    sf::FloatRect playAgainBounds = playAgainText.getLocalBounds();
    playAgainText.setOrigin({ playAgainBounds.position.x + playAgainBounds.size.x / 2.f,
        playAgainBounds.position.y + playAgainBounds.size.y / 2.f });
    playAgainText.setPosition({ windowSizeF.x / 2.f, 500.f });
    window.draw(playAgainText);

}

void drawFinalScoreScreen(sf::RenderWindow& window, const sf::Font& font, RoundState round) {
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2f windowSizeF(static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y));

    std::string outOfMoney;
    std::string winner;
    if (round.playerChips <= 0) {
        outOfMoney = "YOU RAN OUT OF MONEY";
        winner = "COMPUTER TAKES THE LOT";
    }
    else if (round.computerChips <= 0) {
        outOfMoney = "COMPUTER RAN OUT OF MONEY";
        winner = "YOU TAKE THE LOT";
    }
    else {
        outOfMoney = "";
        winner = "";
    }

    sf::Text outText(font);
    outText.setString(outOfMoney);
    outText.setCharacterSize(36);
    outText.setFillColor(sf::Color::Red);
    sf::FloatRect outBounds = outText.getLocalBounds();
    outText.setOrigin({ outBounds.position.x + outBounds.size.x / 2.f,
    outBounds.position.y + outBounds.size.y / 2.f });
    outText.setPosition({ windowSizeF.x / 2.f, windowSizeF.y * 0.3f });
    window.draw(outText);

    sf::Text winnerText(font);
    winnerText.setString(winner);
    winnerText.setCharacterSize(28);
    winnerText.setFillColor(sf::Color::Yellow);
    sf::FloatRect winnerBounds = winnerText.getLocalBounds();
    winnerText.setOrigin({ winnerBounds.position.x + winnerBounds.size.x / 2.f,
    winnerBounds.position.y + winnerBounds.size.y / 2.f });
    winnerText.setPosition({ windowSizeF.x / 2.f, windowSizeF.y * 0.45f });
    window.draw(winnerText);

}



void ChatBox::modifyUserMessage(std::string input) {
    user_msg = input;
    return;
}
void ChatBox::modifyComputerMessage(std::string input) {
    computer_msg = input;
    return;
}
std::string ChatBox::viewUserMessage() {
    return user_msg;
}
std::string ChatBox::viewComputerMessage() {
    return computer_msg;
}

void ChatBox::toggleChatBox(bool signal) {
    toggle = signal;
}


void ChatBox::displayChatBox(sf::RenderWindow& window,
     sf::Font& font)
{

    if (toggle == false)
        return;
    if (user_msg == "")
        return;


    sf::Vector2f popupSize(150.f, 340.f);
    float popupX = 5.f;
    float popupY = (600.f - popupSize.y) - 5.f;

    sf::RectangleShape popup(popupSize);
    popup.setPosition({ popupX, popupY });
    popup.setFillColor(sf::Color(40, 40, 40, 180));
    popup.setOutlineThickness(2.f);
    popup.setOutlineColor(sf::Color(255, 255, 255, 120));

    sf::Text title(font);
    title.setString("Player activity: ");
    title.setCharacterSize(12);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Italic);

    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({ titleBounds.position.x + titleBounds.size.x / 2.f,
                      titleBounds.position.y + titleBounds.size.y / 2.f });
    //the focus point of the text!!
    title.setPosition({ popupX + popupSize.x / 2.f,
                        popupY + 22.f });

    sf::Text userMsg(font);
    userMsg.setString(user_msg);
    userMsg.setCharacterSize(14);
    userMsg.setFillColor(sf::Color::White);

    sf::FloatRect userMsgBounds = userMsg.getLocalBounds();
    userMsg.setOrigin({ userMsgBounds.position.x + userMsgBounds.size.x / 2.f,
                        userMsgBounds.position.y + userMsgBounds.size.y / 2.f });
    userMsg.setPosition({ popupX + popupSize.x / 2.f,
                          popupY + 82.f });


    sf::Text title2(font);
    title2.setString("Computer activity: ");
    title2.setCharacterSize(12);
    title2.setFillColor(sf::Color::White);
    title2.setStyle(sf::Text::Italic);

    sf::FloatRect title2Bounds = title2.getLocalBounds();
    title2.setOrigin({ title2Bounds.position.x + title2Bounds.size.x / 2.f,
                      title2Bounds.position.y + title2Bounds.size.y / 2.f });
    title2.setPosition({ popupX + popupSize.x / 2.f,
                        popupY + popupSize.y / 2.f });

    sf::Text compMsg(font);
    compMsg.setString(computer_msg);
    compMsg.setCharacterSize(14);
    compMsg.setFillColor(sf::Color::Red);

    sf::FloatRect compMsgBounds = compMsg.getLocalBounds();
    compMsg.setOrigin({ compMsgBounds.position.x + compMsgBounds.size.x / 2.f,
                        compMsgBounds.position.y + compMsgBounds.size.y / 2.f });
    compMsg.setPosition({ popupX + popupSize.x / 2.f,
                          (popupY + popupSize.y / 2.f) + 40.f });




    window.draw(popup);
    window.draw(title);
    window.draw(userMsg);
    window.draw(title2);
    window.draw(compMsg);

}
