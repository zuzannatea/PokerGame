#pragma once
#include "handscorer.h"
#include "handcomparer.h"
#include "utils.h"
#include <random>
#include <iostream>
#include <cstdlib>
#include <string>
#include <algorithm>
#include "graphics.h"

enum class GameMove { Check, Raise, Fold };


struct RoundState {

    Card playerHand[7];
    Card computerHand[7];
    Card community[5];

    ScoredHand computerResult;
    ScoredHand playerResult;

    GameMove playerMove;
    GameMove aiMove;

    int revealedCommunity = 0;

    int playerChips = 1000;
    int computerChips = 1000;
    int currentBet = 0;
    bool justBet = false;
    bool playerFolded;
    bool computerFolded;
    int winner = 0;
    void updateMoney(int amount);
    void UpCommunityCard();

};

RoundState ResetRound(std::mt19937& g);
RoundState StartRound(std::mt19937& g);
void FindResults(RoundState& state);
//RoundState AddPlayerChips(RoundState& state, int chips);
//RoundState AddComputerChips(RoundState& state, int chips);
Card* CombineCards(Card* hand, RoundState state);
//int ComputerDecision(RoundState& state);
//RoundState StartRound(std::mt19937& g, int playerChips, int computerChips);
//void RevealNextCommunityCard(RoundState & round);
//RoundState ModifyPlayerChips 
//RoundState ModifyComputerChips
//RoundState RevealResults(Hand& player, Hand& computer) <- needs to return Card hand
//
// main.cpp
//void DisplayText
