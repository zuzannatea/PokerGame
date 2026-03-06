#include "gamelogic.h"
#include "uiController.h"
#include <iostream>


PokerGame::~PokerGame() {
    delete player;
    delete aiPlayer;
}

PokerGame::PokerGame(sf::RenderWindow& window, sf::Font& font) : window(window), font(font) {
        uiController = new UIController(this, window, font);
        player = new Player();
        aiPlayer = new AIPlayer();
        roundState = ::StartRound(rng);
        gameProgress = GameProgress::Start;

}
void PokerGame::AdvanceGameProgress() {
    roundState.UpCommunityCard();
    if (gameProgress != GameProgress::Showdown) { gameProgress = static_cast<GameProgress>(static_cast<int>(gameProgress) + 1); }
    if (gameProgress == GameProgress::Preflop) { 
        uiController->SetState("startingBetScreen"); 
    }
    if (gameProgress == GameProgress::Showdown) {FinishGameProgress();}
    if (gameProgress == GameProgress::Start) { ResetGameProgress(); }
    if ((gameProgress == GameProgress::Flop) || (gameProgress == GameProgress::River) || (gameProgress == GameProgress::Turn))
    { uiController->SetState("bettingScreen"); uiController->GetChatbox()->toggleChatBox(true);
    }
    
}
void PokerGame::CheckForBankrupcy() {
    if (player->m_bankRoll.ShowAmount() <= 0) { 
        roundState.playerChips = 0;  
        uiController->SetState("finalScoreScreen");
        uiController->GetChatbox()->toggleChatBox(false);
    }
    else if (aiPlayer->m_bankRoll.ShowAmount() <= 0) {
        roundState.computerChips = 0;  
        uiController->SetState("finalScoreScreen");
        uiController->GetChatbox()->toggleChatBox(false);
    }

}

void PokerGame::EnterBet(){
    player->m_bankRoll.TryBet(10); aiPlayer->m_bankRoll.TryBet(10);
    roundState.currentBet = 10;
    uiController->GetChatbox()->modifyUserMessage("You placed\na starting bet\nof 10");
    uiController->GetChatbox()->modifyComputerMessage("AI placed\na starting bet\nof 10");


    AdvanceGameProgress();
}
void PokerGame::ResetGameProgress() {
    roundState = ::ResetRound(rng);
    gameProgress = GameProgress::Start;
    uiController->SetState("startScreen");
    uiController->GetChatbox()->toggleChatBox(false);
}
void PokerGame::FinishGameProgress() {
    FindResults(roundState);
    if (roundState.winner == 1) { player->m_bankRoll.CollectPot(); }
    else { aiPlayer->m_bankRoll.CollectPot(); }

    uiController->SetState("resultsScreen");
}
void PokerGame::TryBettingGameProgress() {
        uiController->SetState("raisingScreen");
    }
void PokerGame::PlayerCheck() {
        if (player->m_bankRoll.TryBet(roundState.currentBet)) {
            uiController->GetChatbox()->modifyUserMessage("You checked\nfor a sum\nof " + std::to_string(roundState.currentBet));
            AICheckResponse();
        }
        else {
            PlayerFold();
            //not enough funds to check, automatic loss
        }
    }
void PokerGame::PlayerRaise(int raiseAmount) {
        if (player->m_bankRoll.TryBet(raiseAmount)) {
            roundState.currentBet = raiseAmount;
            uiController->GetChatbox()->modifyUserMessage("You raised\nto a sum\nof " + std::to_string(roundState.currentBet));
            AIRaiseResponse(raiseAmount);
        }
        else {
            uiController->SetState("raisingScreen");
            //try again
        }
    }
void PokerGame::PlayerFold() {
        uiController->GetChatbox()->modifyUserMessage("You folded");

        roundState.playerFolded = true;
        FinishGameProgress();
    }
void PokerGame::AIFold() {
        uiController->GetChatbox()->modifyComputerMessage("AI folded");

        roundState.computerFolded = true;
        FinishGameProgress();
    }
void PokerGame::AIRaiseResponse(int raiseAmount) {
        BetDecision aiResponse = aiPlayer->MakeDecision(roundState);
        if (aiResponse.bet == Bet::Fold) { AIFold(); }
        if (aiResponse.bet == Bet::Check) {
            if (aiPlayer->m_bankRoll.TryBet(aiResponse.amount)) {
                uiController->GetChatbox()->modifyComputerMessage("AI met\nthe bet\nof " + std::to_string(aiResponse.amount));
                AdvanceGameProgress();
            }
            else {
                AIFold();
            }
        }
        if (aiResponse.bet == Bet::Raise) {
            if (aiPlayer->m_bankRoll.TryBet(aiResponse.amount)) {
                roundState.currentBet = aiResponse.amount;
                uiController->GetChatbox()->modifyComputerMessage("AI raised\nthe bet\nto " + std::to_string(aiResponse.amount));
                AdvanceGameProgress();
            }
            else {
                AIRaiseResponse(raiseAmount);
            }

        }
    }
void PokerGame::AICheckResponse() {
        BetDecision aiResponse = aiPlayer->MakeDecision(roundState);
        if (aiResponse.bet == Bet::Fold) { AIFold(); }
        if (aiResponse.bet == Bet::Check) {
            if (aiPlayer->m_bankRoll.TryBet(aiResponse.amount)) {
                uiController->GetChatbox()->modifyComputerMessage("AI met\nthe bet\nof " + std::to_string(aiResponse.amount));
                AdvanceGameProgress();
            }
            else {

                AIFold();
            }
        }
        if (aiResponse.bet == Bet::Raise) {
            if (aiPlayer->m_bankRoll.TryBet(aiResponse.amount)) {
                roundState.currentBet = aiResponse.amount;
                uiController->GetChatbox()->modifyComputerMessage("AI raised\nthe bet\nto " + std::to_string(aiResponse.amount));

                AdvanceGameProgress();
            }
            else {
                AIFold();
            }

        }

    }

void PokerGame::HandleEvent(sf::Event event) {
        uiController->OnEvent(event);
    }
void PokerGame::Draw(sf::RenderWindow& window) {
        uiController->Draw();
    }

RoundState& PokerGame::getGameState() {
        return roundState;
    }

void PokerGame::Update() {
    roundState.updateMoney(player->m_bankRoll.ShowAmount());
    CheckForBankrupcy();

    uiController->Update();
}


void PokerGame::Quit() {
    window.close();
}

void PokerGame::Restart() {
    player->m_bankRoll.Reset();
    aiPlayer->m_bankRoll.Reset();
    roundState = ::StartRound(rng);
    gameProgress = GameProgress::Start;
    uiController->SetState("startScreen");
    uiController->GetChatbox()->toggleChatBox(false);
    uiController->GetChatbox()->modifyComputerMessage("");
    uiController->GetChatbox()->modifyUserMessage("");
}
